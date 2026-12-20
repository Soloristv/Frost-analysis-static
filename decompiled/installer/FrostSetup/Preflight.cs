using System;
using System.Diagnostics;
using System.IO;
using System.Threading;

namespace FrostSetup;

internal static class Preflight
{
	private static readonly string[] StaleProcessNames = new string[4] { "Frost", "FrostSetup", "FrostInj", "decompiler" };

	private static readonly string[] DeepCleanProcessNames = new string[5] { "Frost", "FrostInj", "decompiler", "RobloxPlayerBeta", "RobloxPlayerLauncher" };

	public static void DeepClean()
	{
		int processId = Environment.ProcessId;
		string[] deepCleanProcessNames = DeepCleanProcessNames;
		foreach (string processName in deepCleanProcessNames)
		{
			try
			{
				Process[] processesByName = Process.GetProcessesByName(processName);
				foreach (Process process in processesByName)
				{
					try
					{
						if (process.Id == processId)
						{
							process.Dispose();
							continue;
						}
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
		try
		{
			foreach (string item in Directory.EnumerateFiles(Path.GetTempPath(), "frost-self-*.exe"))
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
		try
		{
			foreach (string item2 in Directory.EnumerateDirectories(Path.GetTempPath(), "frost-stage-*"))
			{
				try
				{
					Directory.Delete(item2, recursive: true);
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
			foreach (string item3 in Directory.EnumerateDirectories(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "Frost.trash-*"))
			{
				try
				{
					Directory.Delete(item3, recursive: true);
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
			Hijack.UnlockAllShims();
		}
		catch
		{
		}
		Thread.Sleep(300);
	}

	public static void KillOtherFrostSetup()
	{
		int processId = Environment.ProcessId;
		try
		{
			Process[] processesByName = Process.GetProcessesByName("FrostSetup");
			foreach (Process process in processesByName)
			{
				try
				{
					if (process.Id == processId)
					{
						process.Dispose();
						continue;
					}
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
		Thread.Sleep(150);
	}

	public static void KillStale()
	{
		int processId = Environment.ProcessId;
		string[] staleProcessNames = StaleProcessNames;
		foreach (string processName in staleProcessNames)
		{
			try
			{
				Process[] processesByName = Process.GetProcessesByName(processName);
				foreach (Process process in processesByName)
				{
					try
					{
						if (process.Id == processId)
						{
							process.Dispose();
							continue;
						}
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
		Thread.Sleep(200);
	}

	public static void EnsureDiskSpace(string path, long needed)
	{
		try
		{
			string pathRoot = Path.GetPathRoot(Path.GetFullPath(path));
			if (!string.IsNullOrEmpty(pathRoot))
			{
				DriveInfo driveInfo = new DriveInfo(pathRoot);
				if (driveInfo.IsReady && driveInfo.AvailableFreeSpace < needed)
				{
					long value = driveInfo.AvailableFreeSpace / 1048576;
					long value2 = needed / 1048576;
					throw new IOException($"Not enough free space on {pathRoot} to install Frost. Need about {value2} MB, you have {value} MB. " + "Free up some space (empty Recycle Bin, delete big downloads) and try again.");
				}
			}
		}
		catch (IOException)
		{
			throw;
		}
		catch
		{
		}
	}

	public static void RetryIO(Action op, int tries = 4)
	{
		Exception ex = null;
		for (int i = 0; i < tries; i++)
		{
			try
			{
				op();
				return;
			}
			catch (IOException ex2)
			{
				ex = ex2;
			}
			catch (UnauthorizedAccessException ex3)
			{
				ex = ex3;
			}
			Thread.Sleep(250 + i * 250);
		}
		throw ex ?? new IOException("file operation failed after retries");
	}

	public static bool WaitFilesFree(string dir, int maxMs)
	{
		if (!Directory.Exists(dir))
		{
			return true;
		}
		int num = Environment.TickCount + maxMs;
		while (Environment.TickCount < num)
		{
			bool flag = true;
			try
			{
				foreach (string item in Directory.EnumerateFiles(dir, "*", SearchOption.TopDirectoryOnly))
				{
					try
					{
						using (new FileStream(item, FileMode.Open, FileAccess.Write, FileShare.None))
						{
						}
					}
					catch
					{
						flag = false;
						break;
					}
				}
			}
			catch
			{
				return false;
			}
			if (flag)
			{
				return true;
			}
			Thread.Sleep(200);
		}
		return false;
	}
}
