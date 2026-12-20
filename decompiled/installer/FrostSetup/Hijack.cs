using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Text.Json;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using Microsoft.Win32;

namespace FrostSetup;

internal static class Hijack
{
	private static readonly string[] HijackFiles = new string[1] { "RobloxPlayerBeta.dll" };

	private const string BackupSuffix = ".frost-orig";

	private static readonly string[] KnownLaunchers = new string[9] { "Roblox", "Bloxstrap", "Fishstrap", "Voidstrap", "Froststrap", "Bubblestrap", "Bloxstrap-Plus", "ExploitStrap", "Syntax" };

	private static readonly object _deployLock = new object();

	private static readonly Dictionary<string, (long liveLen, long liveTicks, long srcLen, long srcTicks)> _verified = new Dictionary<string, (long, long, long, long)>(StringComparer.OrdinalIgnoreCase);

	private static string[] HijackFilesFor(string installDir)
	{
		return BuildManifest.ReadList(installDir, "hijack") ?? HijackFiles;
	}

	public static List<string> DiscoverLauncherRoots()
	{
		List<string> roots = new List<string>();
		HashSet<string> seen = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
		string text = LocalAppData();
		string[] knownLaunchers = KnownLaunchers;
		foreach (string path in knownLaunchers)
		{
			AddRoot(Path.Combine(text, path));
		}
		AddUserRoots(AddRoot);
		string environmentVariable = Environment.GetEnvironmentVariable("FROST_PROGRAM_FILES_ROOT");
		bool flag = Environment.GetEnvironmentVariable("FROST_HIJACK_ROOT") == null;
		if ((environmentVariable != null) | flag)
		{
			knownLaunchers = ((environmentVariable == null) ? new string[2]
			{
				Environment.GetFolderPath(Environment.SpecialFolder.ProgramFiles),
				Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86)
			} : new string[1] { environmentVariable });
			foreach (string text2 in knownLaunchers)
			{
				if (!string.IsNullOrEmpty(text2))
				{
					string text3 = Path.Combine(text2, "Roblox");
					if (LooksLikeRobloxRoot(text3))
					{
						AddRoot(text3);
					}
				}
			}
		}
		try
		{
			if (!Directory.Exists(text))
			{
				return roots;
			}
			knownLaunchers = Directory.GetDirectories(text);
			foreach (string text4 in knownLaunchers)
			{
				if (!seen.Contains(text4) && LooksLikeRobloxRoot(text4))
				{
					AddRoot(text4);
				}
			}
		}
		catch
		{
		}
		return roots;
		void AddRoot(string absPath)
		{
			if (!string.IsNullOrEmpty(absPath) && seen.Add(absPath))
			{
				roots.Add(absPath);
			}
		}
	}

	private static string UserRobloxPathsFile()
	{
		return Path.Combine(LocalAppData(), "Frost", "data", "roblox-paths.txt");
	}

	private static void AddUserRoots(Action<string> addRoot)
	{
		try
		{
			string path = UserRobloxPathsFile();
			if (!File.Exists(path))
			{
				try
				{
					Directory.CreateDirectory(Path.GetDirectoryName(path));
					File.WriteAllText(path, "# Add a Roblox / exploit-strap folder here, one per line, to make Frost\r\n# inject into a Roblox that lives outside the usual AppData location\r\n# (another drive, a custom launcher, etc). Point at the launcher folder\r\n# that contains a \"Versions\" folder - for example:\r\n#   D:\\MyStrap\r\n#   C:\\Games\\ExploitStrap\r\n# The Roblox there must be the version Frost supports (see the About page);\r\n# use your strap's version override to match it if needed.\r\n");
					return;
				}
				catch
				{
					return;
				}
			}
			string[] array = File.ReadAllLines(path);
			for (int i = 0; i < array.Length; i++)
			{
				string text = array[i].Trim().Trim('"');
				if (text.Length == 0 || text.StartsWith("#"))
				{
					continue;
				}
				try
				{
					string text2 = NormalizeToRoot(text);
					if (!string.IsNullOrEmpty(text2))
					{
						addRoot(text2);
					}
				}
				catch
				{
				}
			}
		}
		catch
		{
		}
	}

	private static string NormalizeToRoot(string p)
	{
		p = p.TrimEnd('\\', '/');
		if (!Directory.Exists(p))
		{
			return null;
		}
		if (LooksLikeRobloxRoot(p))
		{
			return p;
		}
		try
		{
			foreach (string item in Directory.EnumerateDirectories(p))
			{
				if (Path.GetFileName(item).StartsWith("version-", StringComparison.OrdinalIgnoreCase) && File.Exists(Path.Combine(item, "RobloxPlayerBeta.exe")))
				{
					return Path.GetDirectoryName(p);
				}
			}
		}
		catch
		{
		}
		if (Path.GetFileName(p).StartsWith("version-", StringComparison.OrdinalIgnoreCase))
		{
			string directoryName = Path.GetDirectoryName(p);
			string text = (string.IsNullOrEmpty(directoryName) ? null : Path.GetDirectoryName(directoryName));
			if (!string.IsNullOrEmpty(text))
			{
				return text;
			}
		}
		return p;
	}

	private static IEnumerable<string> VersionContainers(string launcherRoot)
	{
		List<string> list;
		try
		{
			list = Directory.EnumerateDirectories(launcherRoot).ToList();
		}
		catch
		{
			yield break;
		}
		foreach (string item in list)
		{
			bool flag = false;
			try
			{
				foreach (string item2 in Directory.EnumerateDirectories(item))
				{
					if (Path.GetFileName(item2).StartsWith("version-", StringComparison.OrdinalIgnoreCase) && File.Exists(Path.Combine(item2, "RobloxPlayerBeta.exe")))
					{
						flag = true;
						break;
					}
				}
			}
			catch
			{
			}
			if (flag)
			{
				yield return item;
			}
		}
	}

	private static bool LooksLikeRobloxRoot(string dir)
	{
		try
		{
			return VersionContainers(dir).Any();
		}
		catch
		{
			return false;
		}
	}

	private static string DetectAnyInstalledRobloxVersion()
	{
		foreach (string item in DiscoverLauncherRoots())
		{
			try
			{
				foreach (string item2 in VersionContainers(item))
				{
					foreach (string item3 in Directory.EnumerateDirectories(item2))
					{
						string fileName = Path.GetFileName(item3);
						if (fileName.StartsWith("version-", StringComparison.OrdinalIgnoreCase) && File.Exists(Path.Combine(item3, "RobloxPlayerBeta.exe")))
						{
							return fileName;
						}
					}
				}
			}
			catch
			{
			}
		}
		return "";
	}

	private static bool IsUwpRobloxInstalled()
	{
		try
		{
			string folderPath = Environment.GetFolderPath(Environment.SpecialFolder.ProgramFiles);
			if (string.IsNullOrEmpty(folderPath))
			{
				return false;
			}
			string path = Path.Combine(folderPath, "WindowsApps");
			if (!Directory.Exists(path))
			{
				return false;
			}
			using IEnumerator<string> enumerator = Directory.EnumerateDirectories(path, "ROBLOXCORPORATION.ROBLOX_*").GetEnumerator();
			if (enumerator.MoveNext())
			{
				_ = enumerator.Current;
				return true;
			}
		}
		catch
		{
		}
		return false;
	}

	private static string LocalAppData()
	{
		return Environment.GetEnvironmentVariable("FROST_HIJACK_ROOT") ?? Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
	}

	public static async Task DeployAsync(string installDir, Action<string> post)
	{
		string text = ReadSupportedVersion(installDir);
		if (string.IsNullOrEmpty(text))
		{
			throw new InvalidOperationException("roblox-version.txt missing from install bundle.");
		}
		string[] targets = FindMatchingVersionFolders(text);
		if (targets.Length == 0)
		{
			if (IsUwpRobloxInstalled())
			{
				throw new InvalidOperationException("Microsoft Store Roblox is installed. Frost needs the desktop Roblox from roblox.com/download. Uninstall the Store version, install the desktop version, then re-run Frost setup.");
			}
			string text2 = DetectAnyInstalledRobloxVersion();
			if (!string.IsNullOrEmpty(text2))
			{
				throw new InvalidOperationException($"Roblox is on version {text2}, but this Frost build supports {text}. " + "A new Frost build matching " + text2 + " is on the way — try again shortly. Meanwhile you can keep Roblox on the supported version from Frost's Versions page.");
			}
			throw new InvalidOperationException("Roblox " + text + " not found on this PC. Install the standard desktop Roblox from roblox.com/download, then re-run Frost setup. If your Roblox lives on another drive or a custom launcher, add its folder to " + UserRobloxPathsFile() + " (one path per line) and try again.");
		}
		PostStatus(post, "preparing Roblox folder...", 88);
		await ForceCloseRobloxAsync(post);
		KillAll("RobloxPlayerLauncher");
		HashSet<string> hashSet = new HashSet<string>(targets, StringComparer.OrdinalIgnoreCase);
		string[] array = VersionFolders();
		foreach (string text3 in array)
		{
			if (!hashSet.Contains(text3))
			{
				RestoreFolder(text3);
			}
		}
		int num = 0;
		string text4 = null;
		array = targets;
		foreach (string path in array)
		{
			try
			{
				string[] array2 = HijackFilesFor(installDir);
				for (int j = 0; j < array2.Length; j++)
				{
					string text5 = Path.Combine(installDir, array2[j]);
					if (!File.Exists(text5))
					{
						throw new InvalidOperationException("Install bundle incomplete: " + array2[j] + " missing. Antivirus may have quarantined it  - add %LOCALAPPDATA%\\Frost as a Defender exclusion and re-run setup.");
					}
					string text6 = Path.Combine(path, array2[j]);
					string text7 = text6 + ".frost-orig";
					if (File.Exists(text6))
					{
						SetReadOnly(text6, on: false);
						RunIcacls(text6, "/remove:d", "*S-1-1-0");
					}
					if (File.Exists(text6) && !File.Exists(text7))
					{
						File.Move(text6, text7);
					}
					PostStatus(post, "deploying " + array2[j] + "...", 92);
					File.Copy(text5, text6, overwrite: true);
					long length = new FileInfo(text5).Length;
					if (!File.Exists(text6) || new FileInfo(text6).Length != length)
					{
						throw new InvalidOperationException(array2[j] + " didn't land in the Roblox folder (antivirus likely removed it as it was written). Add %LOCALAPPDATA%\\Frost AND your Roblox Versions folder as Defender exclusions, then re-run setup.");
					}
				}
				num++;
			}
			catch (Exception ex)
			{
				text4 = ex.Message;
			}
		}
		if (num == 0)
		{
			throw new InvalidOperationException("Couldn't deploy to any Roblox folder" + ((text4 != null) ? (" (" + text4 + ")") : "") + ". Close Roblox and all launchers, then re-run setup.");
		}
		PostStatus(post, $"deployed to {num} folder{((num == 1) ? "" : "s")}", 96);
	}

	public static void RemovePrevious(string installDir)
	{
		string[] array = VersionFolders();
		for (int i = 0; i < array.Length; i++)
		{
			RestoreFolder(array[i]);
		}
	}

	public static async Task ReapplyAsync(string installDir, Action<string> post)
	{
		try
		{
			string text = ReadSupportedVersion(installDir);
			if (string.IsNullOrEmpty(text))
			{
				return;
			}
			string[] targets = FindMatchingVersionFolders(text);
			if (targets.Length == 0)
			{
				return;
			}
			string[] array = targets;
			foreach (string versionDir in array)
			{
				try
				{
					string[] array2 = HijackFilesFor(installDir);
					foreach (string path in array2)
					{
						string source = Path.Combine(installDir, path);
						if (!File.Exists(source))
						{
							return;
						}
						string live = Path.Combine(versionDir, path);
						string backup = live + ".frost-orig";
						long length = new FileInfo(source).Length;
						if (File.Exists(live) && new FileInfo(live).Length == length)
						{
							continue;
						}
						KillAll("RobloxPlayerBeta");
						KillAll("RobloxPlayerLauncher");
						KillAll("Frost");
						await Task.Delay(300);
						if (File.Exists(live))
						{
							SetReadOnly(live, on: false);
							RunIcacls(live, "/remove:d", "*S-1-1-0");
							if (!File.Exists(backup))
							{
								try
								{
									File.Move(live, backup);
								}
								catch
								{
									try
									{
										File.Delete(live);
									}
									catch
									{
									}
								}
							}
							else
							{
								try
								{
									File.Delete(live);
								}
								catch
								{
								}
							}
						}
						try
						{
							File.Copy(source, live, overwrite: true);
						}
						catch
						{
						}
					}
				}
				catch
				{
				}
			}
			HashSet<string> hashSet = new HashSet<string>(targets, StringComparer.OrdinalIgnoreCase);
			string[] array3 = VersionFolders();
			foreach (string text2 in array3)
			{
				if (!hashSet.Contains(text2))
				{
					RestoreFolder(text2);
				}
			}
		}
		catch
		{
		}
	}

	public static void DeployToFolder(string folder, string installDir)
	{
		if (string.IsNullOrEmpty(folder))
		{
			return;
		}
		try
		{
			if (!Directory.Exists(folder))
			{
				return;
			}
		}
		catch
		{
			return;
		}
		lock (_deployLock)
		{
			string[] array = HijackFilesFor(installDir);
			foreach (string name in array)
			{
				try
				{
					DeployOneFileNonDestructive(folder, name, installDir);
				}
				catch
				{
				}
			}
		}
	}

	private static bool LiveMatchesSource(string live, string source)
	{
		FileInfo fileInfo;
		FileInfo fileInfo2;
		try
		{
			fileInfo = new FileInfo(live);
			fileInfo2 = new FileInfo(source);
			if (!fileInfo.Exists || !fileInfo2.Exists)
			{
				return false;
			}
			if (fileInfo.Length != fileInfo2.Length)
			{
				return false;
			}
		}
		catch
		{
			return false;
		}
		long ticks = fileInfo.LastWriteTimeUtc.Ticks;
		long ticks2 = fileInfo2.LastWriteTimeUtc.Ticks;
		lock (_verified)
		{
			if (_verified.TryGetValue(live, out (long, long, long, long) value) && value.Item1 == fileInfo.Length && value.Item2 == ticks && value.Item3 == fileInfo2.Length && value.Item4 == ticks2)
			{
				return true;
			}
		}
		if (!StreamsEqual(live, source))
		{
			return false;
		}
		lock (_verified)
		{
			_verified[live] = (fileInfo.Length, ticks, fileInfo2.Length, ticks2);
		}
		return true;
	}

	private static bool StreamsEqual(string a, string b)
	{
		try
		{
			using FileStream s = File.OpenRead(a);
			using FileStream s2 = File.OpenRead(b);
			byte[] array = new byte[131072];
			byte[] array2 = new byte[131072];
			int num;
			int num2;
			do
			{
				num = ReadFull(s, array);
				num2 = ReadFull(s2, array2);
				if (num != num2)
				{
					return false;
				}
				if (num == 0)
				{
					return true;
				}
			}
			while (array.AsSpan(0, num).SequenceEqual(array2.AsSpan(0, num2)));
			return false;
		}
		catch
		{
			return false;
		}
	}

	private static int ReadFull(Stream s, byte[] buf)
	{
		int i;
		int num;
		for (i = 0; i < buf.Length; i += num)
		{
			if ((num = s.Read(buf, i, buf.Length - i)) <= 0)
			{
				break;
			}
		}
		return i;
	}

	private static void DeployOneFileNonDestructive(string folder, string name, string installDir)
	{
		string text = Path.Combine(installDir, name);
		if (!File.Exists(text))
		{
			return;
		}
		string text2 = Path.Combine(folder, name);
		string text3 = text2 + ".frost-orig";
		if (LiveMatchesSource(text2, text))
		{
			SetReadOnly(text2, on: false);
			RunIcacls(text2, "/remove:d", "*S-1-1-0");
			return;
		}
		if (File.Exists(text2))
		{
			SetReadOnly(text2, on: false);
			RunIcacls(text2, "/remove:d", "*S-1-1-0");
			if (!File.Exists(text3))
			{
				try
				{
					File.Move(text2, text3, overwrite: false);
				}
				catch
				{
					return;
				}
			}
			else
			{
				try
				{
					File.Delete(text2);
				}
				catch
				{
					return;
				}
			}
		}
		lock (_verified)
		{
			_verified.Remove(text2);
		}
		try
		{
			File.Copy(text, text2, overwrite: true);
		}
		catch
		{
			return;
		}
		SetReadOnly(text2, on: false);
		RunIcacls(text2, "/remove:d", "*S-1-1-0");
	}

	public static void ReapplyAllNonDestructive(string installDir)
	{
		try
		{
			string text = ReadSupportedVersion(installDir);
			if (!string.IsNullOrEmpty(text))
			{
				string[] array = FindMatchingVersionFolders(text);
				for (int i = 0; i < array.Length; i++)
				{
					DeployToFolder(array[i], installDir);
				}
			}
		}
		catch
		{
		}
	}

	public static string ArmForCurrentRoblox(string installDir)
	{
		string text = ReadSupportedVersion(installDir);
		if (string.IsNullOrEmpty(text))
		{
			return null;
		}
		string[] array;
		try
		{
			array = FindMatchingVersionFolders(text);
		}
		catch
		{
			return null;
		}
		if (array.Length != 0)
		{
			string[] array2 = array;
			foreach (string folder in array2)
			{
				try
				{
					DeployToFolder(folder, installDir);
				}
				catch
				{
				}
			}
			try
			{
				HashSet<string> hashSet = new HashSet<string>(array, StringComparer.OrdinalIgnoreCase);
				array2 = VersionFolders();
				foreach (string text2 in array2)
				{
					if (!hashSet.Contains(text2))
					{
						RestoreFolder(text2);
					}
				}
			}
			catch
			{
			}
			return null;
		}
		try
		{
			if (IsUwpRobloxInstalled())
			{
				return "Frost is ready. You have Microsoft Store Roblox — Frost injects into the desktop Roblox from roblox.com/download.";
			}
			string value = DetectAnyInstalledRobloxVersion();
			if (!string.IsNullOrEmpty(value))
			{
				return $"Frost is ready. Roblox is on {value} but this build injects into {text}. Open Frost's Versions page to switch Roblox back — injection resumes automatically.";
			}
		}
		catch
		{
		}
		return "Frost is ready. Install desktop Roblox (or add its folder in data\\roblox-paths.txt), then reopen.";
	}

	public static bool IsDeployedForSupported(string installDir)
	{
		string text = ReadSupportedVersion(installDir);
		if (string.IsNullOrEmpty(text))
		{
			return false;
		}
		string[] array = FindMatchingVersionFolders(text);
		if (array.Length == 0)
		{
			return false;
		}
		string[] array2 = array;
		foreach (string path in array2)
		{
			bool flag = true;
			string[] array3 = HijackFilesFor(installDir);
			foreach (string path2 in array3)
			{
				string text2 = Path.Combine(path, path2);
				if (!File.Exists(text2) || !File.Exists(text2 + ".frost-orig") || !LiveMatchesSource(text2, Path.Combine(installDir, path2)))
				{
					flag = false;
					break;
				}
			}
			if (flag)
			{
				return true;
			}
		}
		return false;
	}

	private static string[] VersionFolders()
	{
		List<string> all = new List<string>();
		foreach (string item in DiscoverLauncherRoots())
		{
			try
			{
				foreach (string item2 in VersionContainers(item))
				{
					string[] directories = Directory.GetDirectories(item2);
					foreach (string text in directories)
					{
						if (Path.GetFileName(text).StartsWith("version-", StringComparison.OrdinalIgnoreCase))
						{
							Add(text);
						}
					}
				}
			}
			catch
			{
			}
		}
		return all.ToArray();
		void Add(string folder)
		{
			if (!string.IsNullOrEmpty(folder) && Directory.Exists(folder) && (File.Exists(Path.Combine(folder, "RobloxPlayerBeta.exe")) || File.Exists(Path.Combine(folder, "RobloxPlayerBeta.dll"))) && !all.Any((string h) => string.Equals(h, folder, StringComparison.OrdinalIgnoreCase)))
			{
				all.Add(folder);
			}
		}
	}

	private static void RestoreFolder(string verDir)
	{
		string[] files;
		try
		{
			files = Directory.GetFiles(verDir, "*.frost-orig");
		}
		catch
		{
			return;
		}
		string[] array = files;
		foreach (string text in array)
		{
			string text2 = text.Substring(0, text.Length - ".frost-orig".Length);
			try
			{
				if (File.Exists(text2))
				{
					SetReadOnly(text2, on: false);
					RunIcacls(text2, "/remove:d", "*S-1-1-0");
					File.Delete(text2);
				}
				File.Move(text, text2);
				lock (_verified)
				{
					_verified.Remove(text2);
				}
			}
			catch
			{
			}
		}
	}

	public static string ReadSupportedVersion(string installDir)
	{
		string path = Path.Combine(installDir, "roblox-version.txt");
		try
		{
			return File.Exists(path) ? File.ReadAllText(path).Trim() : null;
		}
		catch
		{
			return null;
		}
	}

	private static string[] FindMatchingVersionFolders(string supported)
	{
		List<string> hits = new List<string>();
		if (Environment.GetEnvironmentVariable("FROST_HIJACK_ROOT") == null)
		{
			try
			{
				using RegistryKey registryKey = Registry.CurrentUser.OpenSubKey("Software\\Classes\\roblox-player\\shell\\open\\command");
				Match match = Regex.Match(Convert.ToString(registryKey?.GetValue("")) ?? "", "\"([^\"]+RobloxPlayerBeta\\.exe)\"", RegexOptions.IgnoreCase);
				if (match.Success && File.Exists(match.Groups[1].Value))
				{
					string directoryName = Path.GetDirectoryName(match.Groups[1].Value);
					if (string.Equals(Path.GetFileName(directoryName), supported, StringComparison.OrdinalIgnoreCase))
					{
						Add(directoryName);
					}
				}
			}
			catch
			{
			}
		}
		foreach (string item in DiscoverLauncherRoots())
		{
			foreach (string item2 in VersionContainers(item))
			{
				try
				{
					Add(Path.Combine(item2, supported));
				}
				catch
				{
				}
			}
		}
		return hits.ToArray();
		void Add(string folder)
		{
			if (!string.IsNullOrEmpty(folder) && Directory.Exists(folder) && File.Exists(Path.Combine(folder, "RobloxPlayerBeta.exe")) && !hits.Any((string h) => string.Equals(h, folder, StringComparison.OrdinalIgnoreCase)))
			{
				hits.Add(folder);
			}
		}
	}

	internal static async Task<bool> WaitForRobloxExitAsync(Action<string> post)
	{
		int num = CountRunningRoblox();
		if (num == 0)
		{
			return true;
		}
		PostRunning(post, "Roblox is running  - close it to apply Frost.", num);
		DateTime deadline = DateTime.UtcNow.AddMinutes(5.0);
		while (DateTime.UtcNow < deadline)
		{
			await Task.Delay(500);
			if (CountRunningRoblox() == 0)
			{
				PostStatus(post, "Roblox closed  - resuming install.", 90);
				return true;
			}
		}
		return false;
	}

	internal static async Task ForceCloseRobloxAsync(Action<string> post, int graceSeconds = 10)
	{
		int num = CountRunningRoblox();
		if (num == 0)
		{
			return;
		}
		string text = "";
		try
		{
			string path = Installer.ActiveBuildDir() ?? Installer.InstallDir();
			if (Directory.Exists(path))
			{
				List<string> list = new List<string>();
				try
				{
					list.AddRange(Directory.EnumerateFiles(path, "*.dll", SearchOption.TopDirectoryOnly));
				}
				catch
				{
				}
				try
				{
					list.AddRange(Directory.EnumerateFiles(path, "*.exe", SearchOption.TopDirectoryOnly));
				}
				catch
				{
				}
				if (list.Count > 0)
				{
					text = Diagnostics.DescribeBlockers(list);
				}
			}
		}
		catch
		{
		}
		string whoSuffix = (string.IsNullOrEmpty(text) ? "" : (" (" + text + ")"));
		for (int s = graceSeconds; s > 0; s--)
		{
			PostRunning(post, $"Closing Roblox in {s}s to apply Frost{whoSuffix}. Save your progress now.", num);
			await Task.Delay(1000);
			num = CountRunningRoblox();
			if (num == 0)
			{
				PostStatus(post, "Roblox closed  - resuming install.", 90);
				return;
			}
		}
		PostStatus(post, "Closing Roblox...", 90);
		KillAll("RobloxPlayerBeta");
		KillAll("RobloxPlayerLauncher");
		for (int s = 0; s < 20; s++)
		{
			if (CountRunningRoblox() == 0)
			{
				break;
			}
			await Task.Delay(250);
		}
		PostStatus(post, "Roblox closed  - resuming install.", 90);
	}

	private static int CountRunningRoblox()
	{
		try
		{
			return Process.GetProcessesByName("RobloxPlayerBeta").Length;
		}
		catch
		{
			return 0;
		}
	}

	internal static void KillAll(string procName)
	{
		try
		{
			Process[] processesByName = Process.GetProcessesByName(procName);
			foreach (Process process in processesByName)
			{
				try
				{
					process.Kill(entireProcessTree: true);
					process.WaitForExit(2000);
				}
				catch
				{
				}
				try
				{
					process.Dispose();
				}
				catch
				{
				}
			}
		}
		catch
		{
		}
	}

	public static void UnlockAllShims()
	{
		foreach (string item in DiscoverLauncherRoots())
		{
			List<string> list;
			try
			{
				list = VersionContainers(item).ToList();
			}
			catch
			{
				continue;
			}
			foreach (string item2 in list)
			{
				List<string> list2;
				try
				{
					list2 = Directory.EnumerateDirectories(item2).ToList();
				}
				catch
				{
					continue;
				}
				foreach (string item3 in list2)
				{
					string text = Path.Combine(item3, "RobloxPlayerBeta.dll");
					if (File.Exists(text))
					{
						try
						{
							SetReadOnly(text, on: false);
						}
						catch
						{
						}
						try
						{
							RunIcacls(text, "/remove:d", "*S-1-1-0");
						}
						catch
						{
						}
					}
				}
			}
		}
	}

	private static void RunIcacls(string file, params string[] args)
	{
		try
		{
			ProcessStartInfo processStartInfo = new ProcessStartInfo(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "icacls.exe"))
			{
				UseShellExecute = false,
				CreateNoWindow = true,
				RedirectStandardOutput = true,
				RedirectStandardError = true
			};
			processStartInfo.ArgumentList.Add(file);
			foreach (string item in args)
			{
				processStartInfo.ArgumentList.Add(item);
			}
			using Process process = Process.Start(processStartInfo);
			if (process == null || process.WaitForExit(15000))
			{
				return;
			}
			try
			{
				process.Kill(entireProcessTree: true);
			}
			catch
			{
			}
		}
		catch
		{
		}
	}

	private static void SetReadOnly(string file, bool on)
	{
		try
		{
			FileAttributes attributes = File.GetAttributes(file);
			File.SetAttributes(file, on ? (attributes | FileAttributes.ReadOnly) : (attributes & ~FileAttributes.ReadOnly));
		}
		catch
		{
		}
	}

	private static void PostStatus(Action<string> post, string text, int pct)
	{
		post(JsonSerializer.Serialize(new
		{
			type = "status",
			text = text,
			pct = pct
		}));
	}

	private static void PostRunning(Action<string> post, string text, int running)
	{
		post(JsonSerializer.Serialize(new
		{
			type = "roblox_running",
			text = text,
			running = running
		}));
	}
}
