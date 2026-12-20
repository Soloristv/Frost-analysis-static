using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Text;
using System.Windows.Forms;

namespace FrostSetup;

internal static class Defender
{
	public enum Result
	{
		AddedSilently,
		AddedElevated,
		Declined,
		NotNeeded,
		NotAvailable
	}

	public static Result TryExclude(string folder, params string[] processes)
	{
		return TryExclude(folder, null, processes);
	}

	public static Result TryExclude(string folder, string[] extraFolders, params string[] processes)
	{
		return Exclude(folder, extraFolders, allowPrompt: true, processes);
	}

	public static Result TryExcludeQuiet(string folder, string[] extraFolders, params string[] processes)
	{
		return Exclude(folder, extraFolders, allowPrompt: false, processes);
	}

	private static Result Exclude(string folder, string[] extraFolders, bool allowPrompt, string[] processes)
	{
		if (!DefenderActive())
		{
			return Result.NotNeeded;
		}
		string script = BuildAddScript(folder, extraFolders, processes);
		string verifyScript = BuildVerifyScript(folder, extraFolders);
		if (Verify(verifyScript))
		{
			return Result.AddedSilently;
		}
		if (RunPwsh(script, elevated: false) && Verify(verifyScript))
		{
			return Result.AddedSilently;
		}
		if (!allowPrompt)
		{
			return Result.Declined;
		}
		for (int i = 0; i < 3; i++)
		{
			if (i > 0 && MessageBox.Show("Windows Defender will probably delete Frost's files during install unless you let Setup add an exclusion.\n\nClick Yes on the next popup to let it through.\n(If you clicked No by mistake, hit Retry.)", "Frost Setup", MessageBoxButtons.RetryCancel, MessageBoxIcon.Exclamation) != DialogResult.Retry)
			{
				return Result.Declined;
			}
			try
			{
				RunPwsh(script, elevated: true);
			}
			catch (Win32Exception)
			{
				continue;
			}
			if (Verify(verifyScript))
			{
				return Result.AddedElevated;
			}
		}
		return Result.Declined;
	}

	private static List<string> AllFolders(string folder, string[] extraFolders)
	{
		List<string> list = new List<string> { folder };
		if (extraFolders != null)
		{
			list.AddRange(extraFolders);
		}
		return (from f in list
			where !string.IsNullOrWhiteSpace(f)
			select f.TrimEnd('\\', '/')).Distinct(StringComparer.OrdinalIgnoreCase).ToList();
	}

	private static string BuildAddScript(string folder, string[] extraFolders, string[] processes)
	{
		string value = string.Join(",", AllFolders(folder, extraFolders).Select(QuotePs));
		string value2 = string.Join(",", processes.Select(QuotePs));
		return $"Add-MpPreference -ExclusionPath @({value}) -ErrorAction SilentlyContinue; Add-MpPreference -ExclusionProcess @({value2}) -ErrorAction SilentlyContinue";
	}

	private static string BuildVerifyScript(string folder, string[] extraFolders)
	{
		string text = string.Join(",", AllFolders(folder, extraFolders).Select(QuotePs));
		return "$ex = @((Get-MpPreference).ExclusionPath); foreach ($p in @(" + text + ")) { if ($ex -notcontains $p) { exit 1 } } exit 0";
	}

	private static string QuotePs(string s)
	{
		return "'" + (s ?? "").Replace("'", "''") + "'";
	}

	private static bool Verify(string verifyScript)
	{
		try
		{
			return RunPwsh(verifyScript, elevated: false);
		}
		catch
		{
			return false;
		}
	}

	private static bool DefenderActive()
	{
		try
		{
			return RunPwsh("try { $s = Get-MpComputerStatus -ErrorAction Stop; if ($s.RealTimeProtectionEnabled -eq $true) { exit 0 } else { exit 1 } } catch { exit 1 }", elevated: false);
		}
		catch
		{
			return false;
		}
	}

	private static bool RunPwsh(string script, bool elevated)
	{
		string text = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "WindowsPowerShell", "v1.0", "powershell.exe");
		if (!File.Exists(text))
		{
			return false;
		}
		string text2 = Convert.ToBase64String(Encoding.Unicode.GetBytes(script));
		ProcessStartInfo processStartInfo = new ProcessStartInfo(text)
		{
			Arguments = "-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -EncodedCommand " + text2,
			UseShellExecute = elevated,
			CreateNoWindow = !elevated,
			WindowStyle = ProcessWindowStyle.Hidden
		};
		if (elevated)
		{
			processStartInfo.Verb = "runas";
		}
		try
		{
			using Process process = Process.Start(processStartInfo);
			if (process == null)
			{
				return false;
			}
			if (!process.WaitForExit(20000))
			{
				try
				{
					process.Kill(entireProcessTree: true);
				}
				catch
				{
				}
				return false;
			}
			return process.ExitCode == 0;
		}
		catch (Win32Exception) when (elevated)
		{
			throw;
		}
		catch
		{
			return false;
		}
	}
}
