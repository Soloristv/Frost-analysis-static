using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices.ComTypes;
using Microsoft.Win32;

namespace FrostSetup;

internal static class Installer
{
	private static volatile string _root;

	public static readonly string[] RequiredFiles = new string[5] { "Frost.exe", "Frost-Module.dll", "FrostInj.exe", "decompiler.exe", "RobloxPlayerBeta.dll" };

	private static string DefaultRoot()
	{
		return Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "Frost");
	}

	private static string LocationFile()
	{
		return Path.Combine(DefaultRoot(), "location.txt");
	}

	public static string InstallDir()
	{
		if (!string.IsNullOrEmpty(_root))
		{
			return _root;
		}
		try
		{
			string path = LocationFile();
			if (File.Exists(path))
			{
				string text = File.ReadAllText(path).Trim();
				if (!string.IsNullOrEmpty(text) && Path.IsPathRooted(text))
				{
					_root = text;
					return text;
				}
			}
		}
		catch
		{
		}
		_root = DefaultRoot();
		return _root;
	}

	public static void SetCustomRoot(string dir)
	{
		if (string.IsNullOrWhiteSpace(dir) || !Path.IsPathRooted(dir))
		{
			return;
		}
		dir = Path.GetFullPath(dir).TrimEnd('\\', '/');
		_root = dir;
		try
		{
			Directory.CreateDirectory(DefaultRoot());
			File.WriteAllText(LocationFile(), dir);
		}
		catch
		{
		}
	}

	public static string BuildsDir()
	{
		return Path.Combine(InstallDir(), "builds");
	}

	public static string DataDir()
	{
		return Path.Combine(InstallDir(), "data");
	}

	public static string CacheDir()
	{
		return Path.Combine(InstallDir(), "cache");
	}

	public static string ActiveTagFile()
	{
		return Path.Combine(InstallDir(), "active.tag");
	}

	public static string BuildDir(string tag)
	{
		return Path.Combine(BuildsDir(), tag);
	}

	public static string[] RequiredFilesFor(string buildDir)
	{
		return BuildManifest.ReadList(buildDir, "required") ?? RequiredFiles;
	}

	public static bool IsValidTag(string tag)
	{
		if (!string.IsNullOrEmpty(tag) && tag.Length <= 128 && tag.IndexOfAny(Path.GetInvalidFileNameChars()) < 0 && !tag.Contains("..") && tag != ".")
		{
			return tag != "..";
		}
		return false;
	}

	public static string InstalledTag()
	{
		try
		{
			string path = ActiveTagFile();
			if (File.Exists(path))
			{
				string text = File.ReadAllText(path).Trim();
				if (!string.IsNullOrEmpty(text))
				{
					return text;
				}
			}
			string path2 = Path.Combine(InstallDir(), "build.tag");
			if (File.Exists(path2))
			{
				string text2 = File.ReadAllText(path2).Trim();
				return string.IsNullOrEmpty(text2) ? null : text2;
			}
		}
		catch
		{
		}
		return null;
	}

	public static string ActiveBuildDir()
	{
		string text = InstalledTag();
		if (!string.IsNullOrEmpty(text))
		{
			return BuildDir(text);
		}
		return null;
	}

	public static bool IsInstalled()
	{
		string text = ActiveBuildDir();
		if (!string.IsNullOrEmpty(text) && File.Exists(Path.Combine(text, "Frost.exe")))
		{
			return true;
		}
		return File.Exists(Path.Combine(InstallDir(), "Frost.exe"));
	}

	public static bool IsHealthy()
	{
		try
		{
			string text = ActiveBuildDir();
			string dir = ((!string.IsNullOrEmpty(text) && Directory.Exists(text)) ? text : InstallDir());
			if (InstalledTag() == null)
			{
				return false;
			}
			return BuildDirHealthy(dir);
		}
		catch
		{
			return false;
		}
	}

	private static bool BuildDirHealthy(string dir)
	{
		try
		{
			string[] array = RequiredFilesFor(dir);
			foreach (string path in array)
			{
				string text = Path.Combine(dir, path);
				if (!File.Exists(text))
				{
					return false;
				}
				if (new FileInfo(text).Length < 1024)
				{
					return false;
				}
			}
			return true;
		}
		catch
		{
			return false;
		}
	}

	public static void RepairActiveTagIfMissing()
	{
		try
		{
			if (string.IsNullOrEmpty(InstalledTag()) && Directory.Exists(BuildsDir()))
			{
				string text = (from d in (from d in Directory.EnumerateDirectories(BuildsDir())
						where !Path.GetFileName(d).StartsWith(".staging-", StringComparison.Ordinal)
						where IsValidTag(Path.GetFileName(d))
						select d).Where(BuildDirHealthy)
					orderby Directory.GetLastWriteTimeUtc(d) descending
					select d).FirstOrDefault();
				if (text != null)
				{
					EnsureDataJunction(text);
					WriteActiveTagAtomic(Path.GetFileName(text));
				}
			}
		}
		catch
		{
		}
	}

	private static string StampFile()
	{
		return Path.Combine(DataDir(), ".install-stamp");
	}

	public static void StampInstall(string tag)
	{
		try
		{
			if (!string.IsNullOrEmpty(tag))
			{
				Directory.CreateDirectory(DataDir());
				(string, long, int) tuple = ReadStamp();
				int num = ((!(tuple.Item1 == tag)) ? 1 : (tuple.Item3 + 1));
				File.WriteAllText(StampFile(), tag + "|" + DateTimeOffset.UtcNow.ToUnixTimeSeconds() + "|" + num);
			}
		}
		catch
		{
		}
	}

	private static (string tag, long utc, int count) ReadStamp()
	{
		try
		{
			string[] array = File.ReadAllText(StampFile()).Trim().Split('|');
			if (array.Length == 3 && long.TryParse(array[1], out var result) && int.TryParse(array[2], out var result2))
			{
				return (tag: array[0], utc: result, count: result2);
			}
		}
		catch
		{
		}
		return (tag: null, utc: 0L, count: 0);
	}

	public static bool LooksLikeAvReEat(string tag)
	{
		if (string.IsNullOrEmpty(tag))
		{
			return false;
		}
		(string, long, int) tuple = ReadStamp();
		if (tuple.Item1 != tag || tuple.Item3 < 2)
		{
			return false;
		}
		long num = DateTimeOffset.UtcNow.ToUnixTimeSeconds() - tuple.Item2;
		if (num >= 0)
		{
			return num < 900;
		}
		return false;
	}

	private static void WriteActiveTagAtomic(string tag)
	{
		Directory.CreateDirectory(InstallDir());
		string text = ActiveTagFile();
		string text2 = text + ".new";
		File.WriteAllText(text2, tag);
		if (File.Exists(text))
		{
			File.Replace(text2, text, null);
		}
		else
		{
			File.Move(text2, text);
		}
		try
		{
			File.WriteAllText(Path.Combine(InstallDir(), "build.tag"), tag);
		}
		catch
		{
		}
	}

	public static void SaveTag(string tag)
	{
		try
		{
			WriteActiveTagAtomic((tag ?? "").Trim());
		}
		catch
		{
		}
	}

	public static void InstallBuild(string stagedPath, string tag)
	{
		if (string.IsNullOrEmpty(tag))
		{
			throw new ArgumentException("tag required");
		}
		if (!IsValidTag(tag))
		{
			throw new ArgumentException("tag contains illegal characters: " + tag);
		}
		if (!File.Exists(Path.Combine(stagedPath, "Frost.exe")))
		{
			throw new InvalidOperationException("Antivirus removed Frost files during install. Open Windows Security → Virus & threat protection → Protection history to restore, or add %LOCALAPPDATA%\\Frost as an exclusion and try again.");
		}
		Directory.CreateDirectory(BuildsDir());
		string text = BuildDir(tag);
		if (Directory.Exists(text))
		{
			if (BuildDirHealthy(text))
			{
				EnsureDataJunction(text);
				WriteActiveTagAtomic(tag);
				return;
			}
			TryDeleteBuild(text);
			if (Directory.Exists(text))
			{
				throw new IOException("A damaged Frost build is locked open and can't be replaced. Close Frost/Roblox and try again.");
			}
		}
		string text2;
		if (IsSameRoot(stagedPath, BuildsDir()))
		{
			text2 = stagedPath;
		}
		else
		{
			text2 = Path.Combine(BuildsDir(), ".staging-" + Guid.NewGuid().ToString("N"));
			CopyDirectory(stagedPath, text2);
			try
			{
				Directory.Delete(stagedPath, recursive: true);
			}
			catch
			{
			}
		}
		Directory.Move(text2, text);
		EnsureDataJunction(text);
		WriteActiveTagAtomic(tag);
	}

	private static bool IsSameRoot(string a, string b)
	{
		try
		{
			return string.Equals(Path.GetPathRoot(Path.GetFullPath(a)), Path.GetPathRoot(Path.GetFullPath(b)), StringComparison.OrdinalIgnoreCase);
		}
		catch
		{
			return false;
		}
	}

	private static void CopyDirectory(string src, string dst)
	{
		Directory.CreateDirectory(dst);
		foreach (string item in Directory.EnumerateFiles(src, "*", SearchOption.AllDirectories))
		{
			string relativePath = Path.GetRelativePath(src, item);
			string text = Path.Combine(dst, relativePath);
			Directory.CreateDirectory(Path.GetDirectoryName(text));
			File.Copy(item, text, overwrite: true);
		}
	}

	private static void EnsureDataJunction(string buildDir)
	{
		Directory.CreateDirectory(DataDir());
		string text = Path.Combine(buildDir, "data");
		if (Directory.Exists(text) && !IsReparsePoint(text))
		{
			try
			{
				foreach (string item in Directory.EnumerateFiles(text, "*", SearchOption.AllDirectories))
				{
					string relativePath = Path.GetRelativePath(text, item);
					string text2 = Path.Combine(DataDir(), relativePath);
					if (File.Exists(text2))
					{
						continue;
					}
					Directory.CreateDirectory(Path.GetDirectoryName(text2));
					try
					{
						File.Move(item, text2);
					}
					catch
					{
						try
						{
							File.Copy(item, text2);
						}
						catch
						{
						}
					}
				}
			}
			catch
			{
			}
			try
			{
				Directory.Delete(text, recursive: true);
			}
			catch
			{
			}
		}
		for (int i = 0; i < 2; i++)
		{
			if (Directory.Exists(text) && IsReparsePoint(text))
			{
				break;
			}
			if (Directory.Exists(text))
			{
				try
				{
					Directory.Delete(text, recursive: false);
				}
				catch
				{
					break;
				}
			}
			ProcessStartInfo startInfo = new ProcessStartInfo
			{
				FileName = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "cmd.exe"),
				Arguments = $"/c mklink /J \"{text}\" \"{DataDir()}\"",
				CreateNoWindow = true,
				UseShellExecute = false,
				RedirectStandardOutput = true,
				RedirectStandardError = true
			};
			try
			{
				using Process process = Process.Start(startInfo);
				process?.WaitForExit(5000);
			}
			catch
			{
			}
		}
	}

	private static bool IsReparsePoint(string path)
	{
		try
		{
			return (new DirectoryInfo(path).Attributes & FileAttributes.ReparsePoint) != 0;
		}
		catch
		{
			return true;
		}
	}

	public static void MigrateFlatIfNeeded()
	{
		try
		{
			string text = InstallDir();
			if (File.Exists(ActiveTagFile()) && Directory.Exists(BuildsDir()))
			{
				SweepStaleFlatRoot();
			}
			else
			{
				if (!File.Exists(Path.Combine(text, "Frost.exe")))
				{
					return;
				}
				string text2 = null;
				try
				{
					string path = Path.Combine(text, "build.tag");
					if (File.Exists(path))
					{
						text2 = File.ReadAllText(path).Trim();
					}
				}
				catch
				{
				}
				if (string.IsNullOrEmpty(text2))
				{
					text2 = "exec-migrated-" + DateTime.UtcNow.ToString("yyyyMMdd-HHmmss");
				}
				string text3 = BuildDir(text2);
				Directory.CreateDirectory(text3);
				string[] requiredFiles = RequiredFiles;
				foreach (string path2 in requiredFiles)
				{
					string path3 = Path.Combine(text, path2);
					if (File.Exists(path3))
					{
						TryClearAcl(path3);
					}
				}
				HashSet<string> hashSet = new HashSet<string>(StringComparer.OrdinalIgnoreCase) { "FrostSetup.exe", "active.tag", "build.tag" };
				HashSet<string> hashSet2 = new HashSet<string>(StringComparer.OrdinalIgnoreCase) { "builds", "cache", "data" };
				foreach (string item in Directory.EnumerateFiles(text).ToList())
				{
					string fileName = Path.GetFileName(item);
					if (!hashSet.Contains(fileName))
					{
						try
						{
							File.Move(item, Path.Combine(text3, fileName), overwrite: true);
						}
						catch
						{
						}
					}
				}
				foreach (string item2 in Directory.EnumerateDirectories(text).ToList())
				{
					string fileName2 = Path.GetFileName(item2);
					if (hashSet2.Contains(fileName2))
					{
						continue;
					}
					if (string.Equals(fileName2, "data", StringComparison.OrdinalIgnoreCase))
					{
						try
						{
							Directory.CreateDirectory(DataDir());
							foreach (string item3 in Directory.EnumerateFileSystemEntries(item2))
							{
								string fileName3 = Path.GetFileName(item3);
								string text4 = Path.Combine(DataDir(), fileName3);
								if (File.Exists(text4) || Directory.Exists(text4))
								{
									continue;
								}
								try
								{
									if (File.Exists(item3))
									{
										File.Move(item3, text4);
									}
									else
									{
										Directory.Move(item3, text4);
									}
								}
								catch
								{
								}
							}
							try
							{
								Directory.Delete(item2, recursive: true);
							}
							catch
							{
							}
						}
						catch
						{
						}
					}
					else
					{
						try
						{
							Directory.Move(item2, Path.Combine(text3, fileName2));
						}
						catch
						{
						}
					}
				}
				EnsureDataJunction(text3);
				WriteActiveTagAtomic(text2);
			}
		}
		catch
		{
		}
	}

	public static void SweepStaleFlatRoot()
	{
		try
		{
			string text = ActiveBuildDir();
			if (string.IsNullOrEmpty(text) || !BuildDirHealthy(text))
			{
				return;
			}
			string path = InstallDir();
			string[] requiredFiles = RequiredFiles;
			foreach (string path2 in requiredFiles)
			{
				string path3 = Path.Combine(path, path2);
				if (File.Exists(path3))
				{
					TryClearAcl(path3);
					try
					{
						File.Delete(path3);
					}
					catch
					{
					}
				}
			}
			try
			{
				string path4 = Path.Combine(path, "build.tag");
				if (File.Exists(path4))
				{
					File.Delete(path4);
				}
			}
			catch
			{
			}
		}
		catch
		{
		}
	}

	private static void TryClearAcl(string path)
	{
		try
		{
			FileInfo fileInfo = new FileInfo(path);
			if ((fileInfo.Attributes & FileAttributes.ReadOnly) != 0)
			{
				fileInfo.Attributes &= ~FileAttributes.ReadOnly;
			}
		}
		catch
		{
		}
		try
		{
			using Process process = Process.Start(new ProcessStartInfo
			{
				FileName = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "icacls.exe"),
				Arguments = "\"" + path + "\" /reset",
				CreateNoWindow = true,
				UseShellExecute = false,
				RedirectStandardOutput = true,
				RedirectStandardError = true
			});
			process?.WaitForExit(3000);
		}
		catch
		{
		}
	}

	public static void PruneOldBuilds(int keep = 2)
	{
		try
		{
			string text = InstalledTag();
			if (string.IsNullOrEmpty(text) || !Directory.Exists(BuildsDir()))
			{
				return;
			}
			var list = (from d in Directory.EnumerateDirectories(BuildsDir())
				where !Path.GetFileName(d).StartsWith(".staging-", StringComparison.Ordinal)
				select new
				{
					Path = d,
					Time = Directory.GetLastWriteTimeUtc(d)
				} into x
				orderby x.Time descending
				select x).ToList();
			int num = 0;
			foreach (var item in list)
			{
				if (string.Equals(Path.GetFileName(item.Path), text, StringComparison.Ordinal) || num < keep)
				{
					num++;
				}
				else
				{
					TryDeleteBuild(item.Path);
				}
			}
			DateTime dateTime = DateTime.UtcNow.AddMinutes(-30.0);
			foreach (string item2 in Directory.EnumerateDirectories(BuildsDir(), ".staging-*"))
			{
				try
				{
					if (Directory.GetCreationTimeUtc(item2) < dateTime)
					{
						Directory.Delete(item2, recursive: true);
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

	private static bool IsProtectedPath(string path)
	{
		try
		{
			string text = Path.GetFullPath(path).TrimEnd('\\', '/');
			string text2 = Path.GetFullPath(DataDir()).TrimEnd('\\', '/');
			string b = Path.GetFullPath(InstallDir()).TrimEnd('\\', '/');
			if (string.Equals(text, text2, StringComparison.OrdinalIgnoreCase))
			{
				return true;
			}
			if (string.Equals(text, b, StringComparison.OrdinalIgnoreCase))
			{
				return true;
			}
			if (text2.StartsWith(text + Path.DirectorySeparatorChar, StringComparison.OrdinalIgnoreCase))
			{
				return true;
			}
			return false;
		}
		catch
		{
			return true;
		}
	}

	private static bool IsBuildDir(string dir)
	{
		try
		{
			if (IsProtectedPath(dir))
			{
				return false;
			}
			string a = Path.GetFullPath(Path.GetDirectoryName(dir) ?? "").TrimEnd('\\', '/');
			string b = Path.GetFullPath(BuildsDir()).TrimEnd('\\', '/');
			return string.Equals(a, b, StringComparison.OrdinalIgnoreCase);
		}
		catch
		{
			return false;
		}
	}

	private static bool UnlinkJunction(string junction)
	{
		try
		{
			using Process process = Process.Start(new ProcessStartInfo
			{
				FileName = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "cmd.exe"),
				Arguments = "/c rmdir \"" + junction + "\"",
				CreateNoWindow = true,
				UseShellExecute = false
			});
			process?.WaitForExit(3000);
		}
		catch
		{
		}
		try
		{
			return !Directory.Exists(junction);
		}
		catch
		{
			return false;
		}
	}

	private static void TryDeleteBuild(string dir)
	{
		if (!IsBuildDir(dir))
		{
			return;
		}
		string text = Path.Combine(dir, "data");
		if (Directory.Exists(text) && IsReparsePoint(text) && !UnlinkJunction(text))
		{
			return;
		}
		try
		{
			string[] requiredFiles = RequiredFiles;
			foreach (string path in requiredFiles)
			{
				string path2 = Path.Combine(dir, path);
				if (File.Exists(path2))
				{
					TryClearAcl(path2);
				}
			}
		}
		catch
		{
		}
		try
		{
			Directory.Delete(dir, recursive: true);
		}
		catch
		{
			if (!IsBuildDir(dir))
			{
				return;
			}
			try
			{
				Process.Start(new ProcessStartInfo
				{
					FileName = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "cmd.exe"),
					Arguments = "/c timeout /t 8 /nobreak >nul & rd /s /q \"" + dir + "\"",
					CreateNoWindow = true,
					UseShellExecute = false
				});
			}
			catch
			{
			}
		}
	}

	public static Process LaunchFrost()
	{
		string text = ActiveBuildDir();
		if (string.IsNullOrEmpty(text) || !File.Exists(Path.Combine(text, "Frost.exe")))
		{
			throw new FileNotFoundException("No active Frost build installed.");
		}
		return Process.Start(new ProcessStartInfo
		{
			FileName = Path.Combine(text, "Frost.exe"),
			WorkingDirectory = "C:\\",
			UseShellExecute = false
		});
	}

	public static void EnsureStableSetupCurrent()
	{
		try
		{
			string processPath = Environment.ProcessPath;
			if (string.IsNullOrEmpty(processPath) || !File.Exists(processPath))
			{
				return;
			}
			Directory.CreateDirectory(InstallDir());
			string text = Path.Combine(InstallDir(), "FrostSetup.exe");
			if (string.Equals(Path.GetFullPath(processPath), Path.GetFullPath(text), StringComparison.OrdinalIgnoreCase))
			{
				return;
			}
			if (!File.Exists(text))
			{
				File.Copy(processPath, text);
				return;
			}
			FileInfo fileInfo = new FileInfo(processPath);
			FileInfo fileInfo2 = new FileInfo(text);
			if (fileInfo.Length != fileInfo2.Length || fileInfo.LastWriteTimeUtc > fileInfo2.LastWriteTimeUtc)
			{
				File.Copy(processPath, text, overwrite: true);
			}
		}
		catch
		{
		}
	}

	public static void RegisterShortcutAndUninstall()
	{
		EnsureStableSetupCurrent();
		string text = Assembly.GetExecutingAssembly().Location;
		if (string.IsNullOrEmpty(text) || !text.EndsWith(".exe", StringComparison.OrdinalIgnoreCase))
		{
			text = Environment.ProcessPath ?? "";
		}
		if (string.IsNullOrEmpty(text))
		{
			return;
		}
		string text2 = Path.Combine(InstallDir(), "FrostSetup.exe");
		if (!File.Exists(text2))
		{
			try
			{
				File.Copy(text, text2);
			}
			catch
			{
			}
		}
		TryCreateShortcut(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.StartMenu), "Programs", "Frost.lnk"), text2, "");
		TryCreateShortcut(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory), "Frost.lnk"), text2, "");
		TryCreateShortcut(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.StartMenu), "Programs", "Uninstall Frost.lnk"), text2, "--uninstall");
		try
		{
			File.WriteAllText(Path.Combine(InstallDir(), "README.txt"), "Frost is installed at " + InstallDir() + "\r\n\r\nLaunch: use the Start Menu / Desktop shortcut (it auto-updates).\r\nUninstall cleanly: Start Menu -> Uninstall Frost\r\n  (or: Settings -> Apps -> Frost -> Uninstall)\r\n\r\nEach build lives in its own subfolder under builds\\ so updates\r\nnever touch the running copy. Your scripts live in data\\ and are\r\nshared across every build.\r\n");
		}
		catch
		{
		}
		try
		{
			using RegistryKey registryKey = Registry.CurrentUser.CreateSubKey("Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Frost");
			registryKey.SetValue("DisplayName", "Frost");
			registryKey.SetValue("DisplayVersion", "1.0.0");
			registryKey.SetValue("Publisher", "Frost");
			registryKey.SetValue("InstallLocation", InstallDir());
			registryKey.SetValue("DisplayIcon", text2);
			registryKey.SetValue("UninstallString", "\"" + text2 + "\" --uninstall");
			registryKey.SetValue("NoModify", 1, RegistryValueKind.DWord);
			registryKey.SetValue("NoRepair", 1, RegistryValueKind.DWord);
		}
		catch
		{
		}
	}

	public static void Uninstall()
	{
		try
		{
			Hijack.RemovePrevious(InstallDir());
		}
		catch
		{
		}
		try
		{
			if (Directory.Exists(BuildsDir()))
			{
				foreach (string item in Directory.EnumerateDirectories(BuildsDir()))
				{
					string[] requiredFiles = RequiredFiles;
					foreach (string path in requiredFiles)
					{
						string path2 = Path.Combine(item, path);
						if (File.Exists(path2))
						{
							TryClearAcl(path2);
						}
					}
					string text = Path.Combine(item, "data");
					if (!Directory.Exists(text) || !IsReparsePoint(text))
					{
						continue;
					}
					try
					{
						using Process process = Process.Start(new ProcessStartInfo
						{
							FileName = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "cmd.exe"),
							Arguments = "/c rmdir \"" + text + "\"",
							CreateNoWindow = true,
							UseShellExecute = false
						});
						process?.WaitForExit(3000);
					}
					catch
					{
					}
				}
			}
		}
		catch
		{
		}
		try
		{
			string path3 = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.StartMenu), "Programs");
			string[] requiredFiles = new string[2] { "Frost.lnk", "Uninstall Frost.lnk" };
			foreach (string path4 in requiredFiles)
			{
				string path5 = Path.Combine(path3, path4);
				try
				{
					if (File.Exists(path5))
					{
						File.Delete(path5);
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
		try
		{
			string path6 = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory), "Frost.lnk");
			if (File.Exists(path6))
			{
				File.Delete(path6);
			}
		}
		catch
		{
		}
		try
		{
			Registry.CurrentUser.DeleteSubKeyTree("Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Frost", throwOnMissingSubKey: false);
		}
		catch
		{
		}
		try
		{
			SecretStore.Clear();
		}
		catch
		{
		}
		try
		{
			Preflight.DeepClean();
		}
		catch
		{
		}
		try
		{
			string text2 = InstallDir();
			if (!Directory.Exists(text2))
			{
				return;
			}
			Process.Start(new ProcessStartInfo
			{
				FileName = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "cmd.exe"),
				Arguments = "/c timeout /t 2 /nobreak >nul & rd /s /q \"" + text2 + "\"",
				CreateNoWindow = true,
				UseShellExecute = false
			});
			try
			{
				using RegistryKey registryKey = Registry.CurrentUser.CreateSubKey("Software\\Microsoft\\Windows\\CurrentVersion\\RunOnce");
				registryKey.SetValue("FrostCleanup", "cmd.exe /c rd /s /q \"" + text2 + "\" 2>nul & reg delete \"HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\RunOnce\" /v FrostCleanup /f 2>nul");
			}
			catch
			{
			}
		}
		catch
		{
		}
	}

	private static void TryCreateShortcut(string lnkPath, string target, string args)
	{
		try
		{
			string directoryName = Path.GetDirectoryName(lnkPath);
			if (!string.IsNullOrEmpty(directoryName))
			{
				Directory.CreateDirectory(directoryName);
			}
			IShellLinkW shellLinkW = (IShellLinkW)new ShellLink();
			shellLinkW.SetPath(target);
			shellLinkW.SetWorkingDirectory(InstallDir());
			if (!string.IsNullOrEmpty(args))
			{
				shellLinkW.SetArguments(args);
			}
			shellLinkW.SetIconLocation(target, 0);
			((IPersistFile)shellLinkW).Save(lnkPath, fRemember: true);
		}
		catch
		{
		}
	}
}
