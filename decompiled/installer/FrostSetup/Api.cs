using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.IO.Compression;
using System.Net.Http;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;
using System.Threading;
using System.Threading.Tasks;

namespace FrostSetup;

internal static class Api
{
	private class VerifyResp
	{
		public bool ok { get; set; }

		public string error { get; set; }

		public string build_tag { get; set; }

		public string payload_url { get; set; }

		public string k_build { get; set; }

		public Manifest manifest { get; set; }

		public string file_base { get; set; }
	}

	private class Manifest
	{
		public List<ManifestFile> files { get; set; }
	}

	private class ManifestFile
	{
		public string name { get; set; }

		public string sha256 { get; set; }

		public long size { get; set; }
	}

	private static readonly HttpClient Http = new HttpClient();

	public static async Task Install(Action<string> post, Action onDone, Action<Process> onLaunched, int attempt = 0, bool forceRepair = false)
	{
		try
		{
			Preflight.KillStale();
			if (forceRepair)
			{
				Status(post, "healing Frost...", 2);
				try
				{
					Preflight.DeepClean();
				}
				catch
				{
				}
				try
				{
					PurgeAllCache();
				}
				catch
				{
				}
			}
			try
			{
				Installer.MigrateFlatIfNeeded();
			}
			catch
			{
			}
			try
			{
				Installer.RepairActiveTagIfMissing();
			}
			catch
			{
			}
			try
			{
				Installer.EnsureStableSetupCurrent();
			}
			catch
			{
			}
			bool flag = !Installer.IsInstalled();
			string folder = Installer.InstallDir();
			string[] array;
			try
			{
				array = Hijack.DiscoverLauncherRoots().ToArray();
			}
			catch
			{
				array = null;
			}
			if (flag)
			{
				Status(post, "preparing Windows Defender...", 3);
				if (Defender.TryExclude(folder, array, "FrostInj.exe", "Frost.exe", "Frost-Module.dll") == Defender.Result.Declined)
				{
					Status(post, "continuing without Defender exclusion...", 4);
				}
				RememberExcludedRoots(array);
			}
			else if (HasUnexcludedRoots(array))
			{
				Status(post, "adding new Roblox folder to Defender...", 4);
				Defender.TryExcludeQuiet(folder, array, "FrostInj.exe", "Frost.exe", "Frost-Module.dll");
				RememberExcludedRoots(array);
			}
			Status(post, "checking Latest Build...", 5);
			VerifyResp verify = await Verify();
			if (forceRepair && !verify.ok)
			{
				for (int i = 0; i < 6; i++)
				{
					if (verify.ok)
					{
						break;
					}
					Status(post, $"reconnecting to update server... ({i + 1}/6)", 5);
					await Task.Delay(3000);
					verify = await Verify();
				}
			}
			bool flag2 = Installer.IsHealthy();
			bool flag3 = verify.ok && !string.IsNullOrEmpty(verify.build_tag) && string.Equals(Installer.InstalledTag(), verify.build_tag, StringComparison.Ordinal);
			if ((!forceRepair & flag2) && (flag3 || !verify.ok))
			{
				string installDir = Installer.ActiveBuildDir() ?? Installer.InstallDir();
				string text = null;
				try
				{
					text = Hijack.ArmForCurrentRoblox(installDir);
				}
				catch
				{
				}
				if (string.IsNullOrEmpty(text))
				{
					Status(post, "Frost is up to date", 100);
				}
				else
				{
					post(JsonSerializer.Serialize(new
					{
						type = "status",
						text = text,
						pct = 100
					}));
				}
				Process obj8 = null;
				try
				{
					obj8 = Installer.LaunchFrost();
				}
				catch
				{
				}
				onLaunched(obj8);
				return;
			}
			if ((forceRepair && !verify.ok) & flag2)
			{
				string installDir2 = Installer.ActiveBuildDir() ?? Installer.InstallDir();
				try
				{
					Hijack.ArmForCurrentRoblox(installDir2);
				}
				catch
				{
				}
				Status(post, "Frost healed (offline - used the installed build)", 100);
				Process obj11 = null;
				try
				{
					obj11 = Installer.LaunchFrost();
				}
				catch
				{
				}
				onLaunched(obj11);
				return;
			}
			if (!verify.ok)
			{
				if (Installer.IsInstalled())
				{
					post(JsonSerializer.Serialize(new
					{
						type = "fail",
						canLaunch = true,
						text = "Couldn't reach the update server (" + (verify.error ?? "server refused") + "). Launch your installed Frost, or try again."
					}));
				}
				else
				{
					Fail(post, verify.error ?? "server refused");
				}
				return;
			}
			if (!forceRepair && Installer.LooksLikeAvReEat(verify.build_tag))
			{
				post(JsonSerializer.Serialize(new
				{
					type = "fail",
					canLaunch = false,
					text = "Your antivirus keeps deleting Frost right after it installs, so re-downloading won't help.\n\nFix it once:\n1. Open Windows Security → Virus & threat protection → Protection history and Restore every Frost / FrostInj / Frost-Module entry.\n2. Add BOTH folders as exclusions (Manage settings → Add or remove exclusions → Folder): %LOCALAPPDATA%\\Frost and your Roblox folder.\n3. If you use Avast / Norton / Kaspersky / Malwarebytes / Bitdefender, add the same two folder exclusions there too — Windows can't do it for them.\n4. Reopen Frost."
				}));
				return;
			}
			Preflight.EnsureDiskSpace(Installer.InstallDir(), 209715200L);
			if (!Installer.IsValidTag(verify.build_tag))
			{
				throw new InvalidOperationException("Update server returned a malformed build id.");
			}
			Directory.CreateDirectory(Installer.BuildsDir());
			string staging = Path.Combine(Installer.BuildsDir(), ".staging-" + Guid.NewGuid().ToString("N"));
			Directory.CreateDirectory(staging);
			string cachedPath = null;
			bool flag4 = verify.manifest?.files != null && verify.manifest.files.Count > 0 && !string.IsNullOrEmpty(verify.file_base) && ManifestCoversRequired(verify.manifest);
			try
			{
				if (flag4)
				{
					await AssembleFromManifest(staging, verify, post);
				}
				else
				{
					Directory.CreateDirectory(Installer.CacheDir());
					PruneStaleCache(verify.build_tag);
					cachedPath = Path.Combine(Installer.CacheDir(), verify.build_tag + ".bin");
					byte[] array2 = null;
					bool fromCache = false;
					if (File.Exists(cachedPath))
					{
						try
						{
							array2 = File.ReadAllBytes(cachedPath);
							fromCache = true;
						}
						catch
						{
							array2 = null;
						}
						if (array2 != null && array2.Length < 1024)
						{
							array2 = null;
						}
						if (array2 == null)
						{
							try
							{
								File.Delete(cachedPath);
							}
							catch
							{
							}
							fromCache = false;
						}
						else
						{
							Status(post, "resuming cached build...", 60);
						}
					}
					if (array2 == null)
					{
						Status(post, "downloading Latest Build...", 15);
						array2 = await Download(verify.payload_url, Progress);
					}
					Status(post, "decrypting payload...", 72);
					byte[] kBuild = Convert.FromBase64String(verify.k_build);
					byte[] plaintext;
					try
					{
						plaintext = SessionCrypto.DecryptBlob(array2, kBuild);
					}
					catch
					{
						try
						{
							File.Delete(cachedPath);
						}
						catch
						{
						}
						if (!fromCache)
						{
							throw;
						}
						Status(post, "cached build was corrupt, re-downloading...", 15);
						array2 = await Download(verify.payload_url, Progress);
						plaintext = SessionCrypto.DecryptBlob(array2, kBuild);
					}
					try
					{
						File.WriteAllBytes(cachedPath, array2);
					}
					catch
					{
					}
					Preflight.RetryIO(() =>
					{
						using MemoryStream stream = new MemoryStream(plaintext);
						using ZipArchive source = new ZipArchive(stream, ZipArchiveMode.Read);
						source.ExtractToDirectory(staging, overwriteFiles: true);
					});
				}
				Status(post, "installing...", 85);
				if (!File.Exists(Path.Combine(staging, "Frost.exe")))
				{
					throw new InvalidOperationException("Antivirus removed Frost files during install. Open Windows Security → Virus & threat protection → Protection history to restore, or add %LOCALAPPDATA%\\Frost as an exclusion and try again.");
				}
				Preflight.RetryIO(() =>
				{
					Installer.InstallBuild(staging, verify.build_tag);
				});
			}
			catch
			{
				try
				{
					if (Directory.Exists(staging))
					{
						Directory.Delete(staging, recursive: true);
					}
				}
				catch
				{
				}
				throw;
			}
			string text2 = Installer.ActiveBuildDir();
			if (text2 == null || !File.Exists(Path.Combine(text2, "Frost.exe")))
			{
				throw new InvalidOperationException("Antivirus removed Frost.exe after install. Open Windows Security → Virus & threat protection → Protection history to restore, or add %LOCALAPPDATA%\\Frost as an exclusion.");
			}
			Installer.StampInstall(verify.build_tag);
			Installer.RegisterShortcutAndUninstall();
			await Hijack.DeployAsync(text2, post);
			if (cachedPath != null)
			{
				try
				{
					File.Delete(cachedPath);
				}
				catch
				{
				}
			}
			try
			{
				Installer.SweepStaleFlatRoot();
			}
			catch
			{
			}
			Status(post, "Frost installed", 100);
			Done(post);
			onDone();
			if (forceRepair)
			{
				Process obj22 = null;
				try
				{
					obj22 = Installer.LaunchFrost();
				}
				catch
				{
				}
				onLaunched(obj22);
			}
			try
			{
				Installer.PruneOldBuilds();
			}
			catch
			{
			}
		}
		catch (Exception ex)
		{
			if (attempt == 0 && (ex is IOException || ex is UnauthorizedAccessException || ex.InnerException is IOException || ex.InnerException is UnauthorizedAccessException))
			{
				Status(post, "clearing a stuck file, retrying...", 8);
				try
				{
					Preflight.DeepClean();
				}
				catch
				{
				}
				await Task.Delay(600);
				await Install(post, onDone, onLaunched, attempt + 1, forceRepair);
				return;
			}
			string text3 = ex.Message;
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
						string text4 = Diagnostics.DescribeBlockers(list);
						if (!string.IsNullOrEmpty(text4))
						{
							text3 = text4 + " is still open. Close it and try again.";
						}
					}
				}
			}
			catch
			{
			}
			if (Installer.IsInstalled())
			{
				post(JsonSerializer.Serialize(new
				{
					type = "fail",
					canLaunch = true,
					text = "Setup failed: " + text3 + ". You can launch your installed Frost, or try again."
				}));
			}
			else
			{
				Fail(post, text3);
			}
		}
		void Progress(long got, long total)
		{
			int pct = ((total > 0) ? (15 + (int)(got * 55 / total)) : 20);
			Status(post, $"downloading... {got / 1048576:N0} MiB", pct);
		}
	}

	private static string ExcludedRootsFile()
	{
		return Path.Combine(Installer.DataDir(), ".defender-roots");
	}

	private static HashSet<string> ReadExcludedRoots()
	{
		HashSet<string> hashSet = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
		try
		{
			string path = ExcludedRootsFile();
			if (File.Exists(path))
			{
				string[] array = File.ReadAllLines(path);
				for (int i = 0; i < array.Length; i++)
				{
					string text = array[i].Trim().TrimEnd('\\', '/');
					if (text.Length > 0)
					{
						hashSet.Add(text);
					}
				}
			}
		}
		catch
		{
		}
		return hashSet;
	}

	private static bool HasUnexcludedRoots(string[] roots)
	{
		if (roots == null || roots.Length == 0)
		{
			return false;
		}
		HashSet<string> hashSet = ReadExcludedRoots();
		foreach (string text in roots)
		{
			if (!string.IsNullOrWhiteSpace(text) && !hashSet.Contains(text.Trim().TrimEnd('\\', '/')))
			{
				return true;
			}
		}
		return false;
	}

	private static void RememberExcludedRoots(string[] roots)
	{
		if (roots == null)
		{
			return;
		}
		try
		{
			Directory.CreateDirectory(Installer.DataDir());
			HashSet<string> hashSet = ReadExcludedRoots();
			foreach (string text in roots)
			{
				if (!string.IsNullOrWhiteSpace(text))
				{
					hashSet.Add(text.Trim().TrimEnd('\\', '/'));
				}
			}
			File.WriteAllLines(ExcludedRootsFile(), hashSet);
		}
		catch
		{
		}
	}

	private static void PurgeAllCache()
	{
		try
		{
			if (!Directory.Exists(Installer.CacheDir()))
			{
				return;
			}
			foreach (string item in Directory.EnumerateFiles(Installer.CacheDir(), "*.bin"))
			{
				try
				{
					File.Delete(item);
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

	private static void PruneStaleCache(string keepTag)
	{
		try
		{
			if (!Directory.Exists(Installer.CacheDir()))
			{
				return;
			}
			foreach (string item in Directory.EnumerateFiles(Installer.CacheDir(), "*.bin"))
			{
				if (!string.Equals(Path.GetFileNameWithoutExtension(item), keepTag, StringComparison.Ordinal))
				{
					try
					{
						File.Delete(item);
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
	}

	private static async Task AssembleFromManifest(string staging, VerifyResp verify, Action<string> post)
	{
		string baseUrl = verify.file_base.TrimEnd('/');
		List<ManifestFile> files = verify.manifest.files;
		Dictionary<string, string> have = IndexExistingBySha();
		int i = 0;
		foreach (ManifestFile f in files)
		{
			i++;
			if (string.IsNullOrEmpty(f.name) || string.IsNullOrEmpty(f.sha256) || f.name.IndexOf("..", StringComparison.Ordinal) >= 0 || Path.IsPathRooted(f.name) || f.name.IndexOf(':') >= 0)
			{
				throw new InvalidOperationException("Update manifest had a bad entry.");
			}
			string dst = Path.Combine(staging, f.name.Replace('/', Path.DirectorySeparatorChar));
			Directory.CreateDirectory(Path.GetDirectoryName(dst));
			if (have.TryGetValue(f.sha256, out var value))
			{
				try
				{
					File.Copy(value, dst, overwrite: true);
					if (Sha256File(dst) == f.sha256)
					{
						continue;
					}
				}
				catch
				{
				}
			}
			Status(post, $"downloading update... ({i}/{files.Count})", 15 + (int)((long)i * 55L / Math.Max(1, files.Count)));
			byte[] array = await Download(baseUrl + "/" + Uri.EscapeDataString(f.name), (long g, long t) =>
			{
			});
			if (Sha256Bytes(array) != f.sha256)
			{
				throw new InvalidOperationException("A downloaded Frost file failed its integrity check. Check your connection (or a VPN/extension altering downloads) and try again.");
			}
			File.WriteAllBytes(dst, array);
		}
	}

	private static bool ManifestCoversRequired(Manifest m)
	{
		string[] requiredFiles = Installer.RequiredFiles;
		foreach (string b in requiredFiles)
		{
			bool flag = false;
			foreach (ManifestFile file in m.files)
			{
				if (string.Equals(file?.name, b, StringComparison.OrdinalIgnoreCase))
				{
					flag = true;
					break;
				}
			}
			if (!flag)
			{
				return false;
			}
		}
		return true;
	}

	private static Dictionary<string, string> IndexExistingBySha()
	{
		Dictionary<string, string> dictionary = new Dictionary<string, string>(StringComparer.Ordinal);
		try
		{
			if (!Directory.Exists(Installer.BuildsDir()))
			{
				return dictionary;
			}
			foreach (string item in Directory.EnumerateDirectories(Installer.BuildsDir()))
			{
				if (Path.GetFileName(item).StartsWith(".staging-", StringComparison.Ordinal))
				{
					continue;
				}
				foreach (string item2 in Directory.EnumerateFiles(item))
				{
					try
					{
						string key = Sha256File(item2);
						if (!dictionary.ContainsKey(key))
						{
							dictionary[key] = item2;
						}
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
		return dictionary;
	}

	private static string Sha256Bytes(byte[] data)
	{
		using SHA256 sHA = SHA256.Create();
		return Convert.ToHexString(sHA.ComputeHash(data)).ToLowerInvariant();
	}

	private static string Sha256File(string path)
	{
		using SHA256 sHA = SHA256.Create();
		using FileStream inputStream = File.OpenRead(path);
		return Convert.ToHexString(sHA.ComputeHash(inputStream)).ToLowerInvariant();
	}

	private static bool IsTransient(int code)
	{
		if (code != 408 && code != 425 && code != 429)
		{
			if (code >= 500)
			{
				return code <= 599;
			}
			return false;
		}
		return true;
	}

	private static async Task<VerifyResp> Verify()
	{
		VerifyResp last = new VerifyResp
		{
			ok = false,
			error = "no response"
		};
		for (int attempt = 1; attempt <= 4; attempt++)
		{
			using StringContent content = new StringContent("{}", Encoding.UTF8, "application/json");
			try
			{
				using CancellationTokenSource cts = new CancellationTokenSource(TimeSpan.FromSeconds(15.0));
				HttpResponseMessage resp = await Http.PostAsync("https://frostauth-avs.pages.dev/verify", content, cts.Token);
				string json = await resp.Content.ReadAsStringAsync();
				if (resp.IsSuccessStatusCode)
				{
					return JsonSerializer.Deserialize<VerifyResp>(json) ?? new VerifyResp
					{
						ok = false,
						error = "bad response"
					};
				}
				string error;
				try
				{
					error = JsonSerializer.Deserialize<Dictionary<string, string>>(json)?.GetValueOrDefault("error") ?? $"http {(int)resp.StatusCode}";
				}
				catch
				{
					error = $"http {(int)resp.StatusCode}";
				}
				last = new VerifyResp
				{
					ok = false,
					error = error
				};
				if (!IsTransient((int)resp.StatusCode))
				{
					return last;
				}
			}
			catch (Exception ex)
			{
				last = new VerifyResp
				{
					ok = false,
					error = "network: " + ex.Message
				};
			}
			if (attempt < 4)
			{
				await Task.Delay(500 * attempt);
			}
		}
		return last;
	}

	private static async Task<byte[]> Download(string url, Action<long, long> progress)
	{
		Exception lastEx = null;
		for (int attempt = 1; attempt <= 4; attempt++)
		{
			try
			{
				using HttpResponseMessage resp = await Http.GetAsync(url, HttpCompletionOption.ResponseHeadersRead);
				if (resp.IsSuccessStatusCode)
				{
					goto IL_015e;
				}
				if (!IsTransient((int)resp.StatusCode) || attempt >= 4)
				{
					resp.EnsureSuccessStatusCode();
					goto IL_015e;
				}
				await Task.Delay(500 * attempt);
				goto end_IL_00b9;
				IL_015e:
				long total = resp.Content.Headers.ContentLength ?? (-1);
				using (Stream stream = await resp.Content.ReadAsStreamAsync())
				{
					using MemoryStream ms = new MemoryStream();
					byte[] buf = new byte[65536];
					long got = 0L;
					DateTime lastPost = DateTime.UtcNow;
					int num;
					while ((num = await stream.ReadAsync(buf)) > 0)
					{
						ms.Write(buf, 0, num);
						got += num;
						if ((DateTime.UtcNow - lastPost).TotalMilliseconds > 100.0)
						{
							progress?.Invoke(got, total);
							lastPost = DateTime.UtcNow;
						}
					}
					progress?.Invoke(got, total);
					if (total > 0 && got != total)
					{
						throw new IOException($"download truncated: received {got} of {total} bytes");
					}
					return ms.ToArray();
				}
				end_IL_00b9:;
			}
			catch (Exception ex) when (attempt < 4)
			{
				lastEx = ex;
				await Task.Delay(500 * attempt);
			}
		}
		throw lastEx ?? new Exception("download failed");
	}

	private static void Status(Action<string> post, string text, int pct)
	{
		post(JsonSerializer.Serialize(new
		{
			type = "status",
			text = text,
			pct = pct
		}));
	}

	private static void Fail(Action<string> post, string text)
	{
		post(JsonSerializer.Serialize(new
		{
			type = "fail",
			text = text
		}));
	}

	private static void Done(Action<string> post)
	{
		post(JsonSerializer.Serialize(new
		{
			type = "done"
		}));
	}
}
