using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using Microsoft.Win32.SafeHandles;

namespace FrostSetup;

internal static class Watcher
{
	public static async Task RunUntilFrostExits(string installDir, Process frostProcess)
	{
		if (frostProcess == null)
		{
			return;
		}
		using CancellationTokenSource cts = new CancellationTokenSource();
		CancellationToken token = cts.Token;
		Task reapply = Task.Run(() => ReapplyLoop(installDir, token));
		Task proc = Task.Run(() => ProcessLoop(installDir, token));
		try
		{
			await frostProcess.WaitForExitAsync(token);
		}
		catch
		{
			while (!token.IsCancellationRequested)
			{
				try
				{
					if (frostProcess.HasExited)
					{
						break;
					}
				}
				catch
				{
					break;
				}
				try
				{
					await Task.Delay(1000, token);
				}
				catch
				{
					break;
				}
			}
		}
		cts.Cancel();
		try
		{
			await Task.WhenAll(reapply, proc);
		}
		catch
		{
		}
	}

	private static async Task ReapplyLoop(string installDir, CancellationToken token)
	{
		while (!token.IsCancellationRequested)
		{
			try
			{
				Hijack.ReapplyAllNonDestructive(installDir);
			}
			catch
			{
			}
			try
			{
				await Task.Delay(5000, token);
			}
			catch
			{
				break;
			}
		}
	}

	private static async Task ProcessLoop(string installDir, CancellationToken token)
	{
		HashSet<int> seen = new HashSet<int>();
		string environmentVariable = Environment.GetEnvironmentVariable("FROST_HIJACK_ROOT");
		bool sandboxActive = !string.IsNullOrEmpty(environmentVariable);
		string sandboxFull = null;
		if (sandboxActive)
		{
			try
			{
				sandboxFull = Path.GetFullPath(environmentVariable).TrimEnd(Path.DirectorySeparatorChar, Path.AltDirectorySeparatorChar);
			}
			catch
			{
				sandboxFull = null;
			}
		}
		string supported = null;
		try
		{
			supported = Hijack.ReadSupportedVersion(installDir);
		}
		catch
		{
		}
		if (string.IsNullOrEmpty(supported))
		{
			return;
		}
		while (!token.IsCancellationRequested)
		{
			try
			{
				HashSet<int> alive = new HashSet<int>();
				Process[] processesByName = Process.GetProcessesByName("RobloxPlayerBeta");
				foreach (Process process in processesByName)
				{
					try
					{
						int id = process.Id;
						alive.Add(id);
						if (seen.Contains(id))
						{
							continue;
						}
						seen.Add(id);
						string text = TryGetImagePath(process);
						if (!string.IsNullOrEmpty(text))
						{
							string directoryName = Path.GetDirectoryName(text);
							if (!string.IsNullOrEmpty(directoryName) && (!sandboxActive || (sandboxFull != null && IsUnderSandbox(directoryName, sandboxFull))) && IsPlausibleLauncherVersion(directoryName, supported))
							{
								Hijack.DeployToFolder(directoryName, installDir);
								goto IL_0177;
							}
						}
					}
					catch
					{
						goto IL_0177;
					}
					continue;
					IL_0177:
					try
					{
						process.Dispose();
					}
					catch
					{
					}
				}
				seen.RemoveWhere((int item) => !alive.Contains(item));
			}
			catch
			{
			}
			try
			{
				await Task.Delay(500, token);
			}
			catch
			{
				break;
			}
		}
	}

	private static bool IsPlausibleLauncherVersion(string folder, string supported)
	{
		try
		{
			if (!string.Equals(Path.GetFileName(folder), supported, StringComparison.OrdinalIgnoreCase))
			{
				return false;
			}
			if ((new DirectoryInfo(folder).Attributes & FileAttributes.ReparsePoint) != 0)
			{
				return false;
			}
			string text = Path.Combine(folder, "RobloxPlayerBeta.dll");
			if (File.Exists(text) && (new FileInfo(text).Attributes & FileAttributes.ReparsePoint) != 0)
			{
				return false;
			}
			return true;
		}
		catch
		{
			return false;
		}
	}

	private static bool IsUnderSandbox(string folder, string sandboxFull)
	{
		try
		{
			string text = Path.GetFullPath(folder).TrimEnd(Path.DirectorySeparatorChar, Path.AltDirectorySeparatorChar);
			if (text.Equals(sandboxFull, StringComparison.OrdinalIgnoreCase))
			{
				return true;
			}
			return text.StartsWith(sandboxFull + Path.DirectorySeparatorChar, StringComparison.OrdinalIgnoreCase);
		}
		catch
		{
			return false;
		}
	}

	private static string TryGetImagePath(Process p)
	{
		try
		{
			SafeProcessHandle safeHandle = p.SafeHandle;
			if (safeHandle == null || safeHandle.IsInvalid)
			{
				try
				{
					return p.MainModule?.FileName;
				}
				catch
				{
					return null;
				}
			}
			int lpdwSize = 32768;
			StringBuilder stringBuilder = new StringBuilder(lpdwSize);
			if (QueryFullProcessImageNameW(safeHandle, 0u, stringBuilder, ref lpdwSize))
			{
				return stringBuilder.ToString();
			}
			try
			{
				return p.MainModule?.FileName;
			}
			catch
			{
				return null;
			}
		}
		catch
		{
			return null;
		}
	}

	[DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
	[return: MarshalAs(UnmanagedType.Bool)]
	private static extern bool QueryFullProcessImageNameW(SafeProcessHandle hProcess, uint dwFlags, StringBuilder lpExeName, ref int lpdwSize);
}
