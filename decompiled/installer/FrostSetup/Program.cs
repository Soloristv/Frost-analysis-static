using System;
using System.Diagnostics;
using System.IO;
using System.Net.Http;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Threading;
using System.Windows.Forms;
using Microsoft.Web.WebView2.Core;
using Microsoft.Win32;

namespace FrostSetup;

internal static class Program
{
	public const string WorkerBase = "https://frostauth-avs.pages.dev";

	public const string AppName = "Frost";

	public const string FolderName = "Frost";

	private static Mutex _singleInstance;

	public static bool ForceRepair;

	[DllImport("user32.dll")]
	private static extern bool SetForegroundWindow(nint hWnd);

	[DllImport("user32.dll")]
	private static extern bool ShowWindow(nint hWnd, int nCmdShow);

	private static bool AcquireSingleInstance(bool forceTakeover)
	{
		try
		{
			_singleInstance = new Mutex(initiallyOwned: true, "Local\\FrostSetup_SingleInstance", out var createdNew);
			if (createdNew)
			{
				return true;
			}
			try
			{
				if (_singleInstance.WaitOne(TimeSpan.FromSeconds(2.0)))
				{
					return true;
				}
			}
			catch (AbandonedMutexException)
			{
				return true;
			}
			if (!forceTakeover && AnyFrostRunning())
			{
				return false;
			}
			Preflight.KillOtherFrostSetup();
			try
			{
				_singleInstance.Dispose();
			}
			catch
			{
			}
			_singleInstance = new Mutex(initiallyOwned: true, "Local\\FrostSetup_SingleInstance", out createdNew);
			if (createdNew)
			{
				return true;
			}
			try
			{
				return _singleInstance.WaitOne(TimeSpan.FromSeconds(3.0));
			}
			catch (AbandonedMutexException)
			{
				return true;
			}
		}
		catch
		{
			return true;
		}
	}

	private static bool AnyFrostRunning()
	{
		try
		{
			return Process.GetProcessesByName("Frost").Length != 0;
		}
		catch
		{
			return false;
		}
	}

	private static void FocusExistingWindow()
	{
		try
		{
			int processId = Environment.ProcessId;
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
					nint mainWindowHandle = process.MainWindowHandle;
					if (mainWindowHandle != IntPtr.Zero)
					{
						ShowWindow(mainWindowHandle, 9);
						SetForegroundWindow(mainWindowHandle);
					}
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

	[STAThread]
	private static int Main(string[] args)
	{
		try
		{
			if (args.Length != 0 && args[0] == "--uninstall")
			{
				Installer.Uninstall();
				return 0;
			}
			string text = "";
			try
			{
				text = (Path.GetFileNameWithoutExtension(Environment.ProcessPath) ?? "").ToLowerInvariant();
			}
			catch
			{
			}
			ForceRepair = Array.IndexOf(args, "--heal") >= 0 || Array.IndexOf(args, "--repair") >= 0 || text.Contains("heal") || text.Contains("repair");
			if (!AcquireSingleInstance(Array.IndexOf(args, "--update") >= 0 || ForceRepair))
			{
				FocusExistingWindow();
				return 0;
			}
			Application.SetHighDpiMode(HighDpiMode.PerMonitorV2);
			Application.EnableVisualStyles();
			Application.SetCompatibleTextRenderingDefault(defaultValue: false);
			Application.SetUnhandledExceptionMode(UnhandledExceptionMode.CatchException);
			Application.ThreadException += (object _, ThreadExceptionEventArgs e) =>
			{
				HandleCrash(e.Exception);
			};
			AppDomain.CurrentDomain.UnhandledException += (object _, UnhandledExceptionEventArgs e) =>
			{
				HandleCrash(e.ExceptionObject as Exception);
			};
			if (!EnsureWindowsSupported())
			{
				return 4;
			}
			if (!EnsureArchitectureSupported())
			{
				return 5;
			}
			if (!EnsureWebView2Runtime())
			{
				return 6;
			}
			if (!EnsureVCRedistInstalled())
			{
				return 7;
			}
			Application.Run(new MainForm());
			return 0;
		}
		catch (Exception ex)
		{
			HandleCrash(ex);
			return 2;
		}
	}

	private static void HandleCrash(Exception ex)
	{
		if (ex == null)
		{
			return;
		}
		string text;
		if (!(ex is WebView2RuntimeNotFoundException))
		{
			if (!(ex is FileNotFoundException fnf))
			{
				if (!(ex is UnauthorizedAccessException ex2))
				{
					if (!(ex is DirectoryNotFoundException))
					{
						if (!(ex is CryptographicException))
						{
							if (!(ex is BadImageFormatException))
							{
								if (ex is IOException ex3)
								{
									if (LooksLikeDiskFull(ex3))
									{
										text = ex3.Message + "\n\nOnce there's room, re-run Setup and it'll finish.";
									}
									else
									{
										IOException ex4 = ex3;
										text = "A file is locked, so Frost can't finish installing.\n\nFix:\n1. Press Ctrl+Shift+Esc to open Task Manager.\n2. End these if they're running: Frost, FrostInj, decompiler, Roblox.\n3. Re-run FrostSetup.\n\nIf it still happens, restart your PC and try again.\n\nDetails: " + ex4.Message;
									}
								}
								else
								{
									text = "Something unexpected went wrong:\n\n" + ex.Message + "\n\nTry redownloading Frost from https://projectfrost.live and running Setup again.\nIf it keeps happening, open a ticket in the Frost Discord and share a screenshot of this box.";
								}
							}
							else
							{
								text = "A file Frost tried to load is incompatible with your Windows.\n\nInstall the latest Microsoft Visual C++ Redistributable (x64) from:\nhttps://aka.ms/vs/17/release/vc_redist.x64.exe\n\nThen re-run FrostSetup.\n\nDetails: " + ex.Message;
							}
						}
						else
						{
							text = "Your download got corrupted on the way here  - Frost can't decrypt it.\n\nThis usually means:\n1. Your network (school/work/VPN) is filtering the download. Try a different network or disable the VPN.\n2. A browser extension changed the bytes. Redownload from https://projectfrost.live with no extensions blocking.\n3. The download ran out of space mid-way. Check disk space and retry.\n\nDetails: " + ex.Message;
						}
					}
					else
					{
						text = "Frost's install folder vanished mid-install  - usually Defender wiped it.\n\nAdd %LOCALAPPDATA%\\Frost as a Defender exclusion, then re-run Setup.\n\n" + ex.Message;
					}
				}
				else
				{
					text = "Windows blocked Frost from writing a file:\n\n" + ex2.Message + "\n\nTry: right-click FrostSetup.exe → Run as administrator.\nIf that still fails, add %LOCALAPPDATA%\\Frost as a Defender exclusion (Virus & threat protection → Exclusions) and run Setup again.";
				}
			}
			else
			{
				text = ClassifyMissingFile(fnf);
			}
		}
		else
		{
			text = WebView2RuntimeMessage();
		}
		try
		{
			MessageBox.Show(text, "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Hand);
		}
		catch
		{
		}
	}

	private static bool LooksLikeDiskFull(IOException io)
	{
		if (io != null && io.Message != null)
		{
			return io.Message.StartsWith("Not enough free space", StringComparison.Ordinal);
		}
		return false;
	}

	private static string ClassifyMissingFile(FileNotFoundException fnf)
	{
		string text = (fnf.FileName + " " + fnf.Message).ToLowerInvariant();
		if (text.Contains("webview2") || text.Contains("microsoft.web"))
		{
			return WebView2RuntimeMessage() + "\n\nMissing file: " + (fnf.FileName ?? fnf.Message);
		}
		if (text.Contains("roblox") || text.Contains("\\versions\\version-"))
		{
			return "Frost couldn't find the Roblox files it hooks into.\n\nFix:\n1. Make sure Roblox is installed and opens by itself at least once.\n   • If you have Microsoft Store Roblox, uninstall it and grab regular Roblox from https://www.roblox.com/download.\n   • If Roblox auto-updated past Frost's supported build, wait for the next Frost release — it usually drops the same day.\n2. Launch Roblox once so its Versions folder gets created.\n3. Run FrostSetup again.\n\nMissing: " + (fnf.FileName ?? fnf.Message);
		}
		if (text.Contains("frost") || text.Contains("\\appdata\\local\\frost"))
		{
			return "Windows Defender (or another antivirus) removed one of Frost's files mid-install.\n\nFix:\n1. Open Windows Security → Virus & threat protection → Manage settings → Add or remove exclusions → Add → Folder.\n2. Paste %LOCALAPPDATA%\\Frost and add it.\n3. Open Protection history and Restore any FrostInj.exe / Frost-Module.dll entry.\n4. If Protection history is empty, check for a second antivirus (Avast, Norton, Malwarebytes, Kaspersky) and add the same exclusion there.\n5. Redownload Frost from https://projectfrost.live and run Setup as administrator.\n\nMissing: " + (fnf.FileName ?? fnf.Message);
		}
		return "A file Frost needed is missing. We don't recognise this one, so it's probably a Windows prerequisite:\n\n" + (fnf.FileName ?? fnf.Message) + "\n\nTry installing the latest Microsoft Visual C++ Redistributable (x64) from https://aka.ms/vs/17/release/vc_redist.x64.exe, then re-run FrostSetup.\nIf it still fails, open a ticket in the Frost Discord and paste a screenshot of this box.";
	}

	private static string WebView2RuntimeMessage()
	{
		return "Your PC is missing the Microsoft Edge WebView2 Runtime  - Frost's UI can't start without it.\n\nFix:\n1. Open https://go.microsoft.com/fwlink/p/?LinkId=2124703 in a browser.\n2. Download and run the \"Evergreen Standalone Installer\" for x64 (MicrosoftEdgeWebView2RuntimeInstallerX64.exe).\n3. After it finishes, launch FrostSetup again.";
	}

	private static bool EnsureWindowsSupported()
	{
		Version version = Environment.OSVersion.Version;
		bool flag = version.Major >= 10;
		bool flag2 = version.Major > 10 || version.Build >= 17763;
		if (flag & flag2)
		{
			return true;
		}
		MessageBox.Show("Frost needs Windows 10 (October 2018 Update, build 17763) or newer.\n\nYour system reports: " + version?.ToString() + "\n\nUpdate Windows from Settings → Windows Update, then re-run FrostSetup.", "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Hand);
		return false;
	}

	private static bool EnsureArchitectureSupported()
	{
		if (RuntimeInformation.OSArchitecture == Architecture.X64)
		{
			return true;
		}
		if (RuntimeInformation.OSArchitecture == Architecture.Arm64)
		{
			return true;
		}
		MessageBox.Show("Frost only runs on 64-bit Windows.\n\nYour system reports: " + RuntimeInformation.OSArchitecture.ToString() + "\n\nIf you're on a 32-bit install there's no path  - the hijack DLL has to match Roblox's bitness, and Roblox dropped 32-bit. You'll need a 64-bit Windows install.", "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Hand);
		return false;
	}

	private static bool EnsureWebView2Runtime()
	{
		if (IsWebView2RuntimeInstalled())
		{
			return true;
		}
		string text = null;
		try
		{
			text = Path.Combine(Path.GetTempPath(), "frost-wv2-" + Guid.NewGuid().ToString("N"));
			Directory.CreateDirectory(text);
			string text2 = Path.Combine(text, "MicrosoftEdgeWebview2Setup.exe");
			using (HttpClient httpClient = new HttpClient
			{
				Timeout = TimeSpan.FromMinutes(5.0)
			})
			{
				byte[] result = httpClient.GetByteArrayAsync("https://go.microsoft.com/fwlink/p/?LinkId=2124703").GetAwaiter().GetResult();
				File.WriteAllBytes(text2, result);
			}
			if (!IsSignedByMicrosoft(text2))
			{
				throw new InvalidOperationException("Downloaded WebView2 installer is not signed by Microsoft  - refusing to run it. Install manually from https://go.microsoft.com/fwlink/p/?LinkId=2124703.");
			}
			using Process process = Process.Start(new ProcessStartInfo(text2)
			{
				Arguments = "/silent /install",
				UseShellExecute = true,
				WindowStyle = ProcessWindowStyle.Normal
			});
			if (process == null)
			{
				throw new InvalidOperationException("Failed to launch the WebView2 bootstrapper.");
			}
			if (!process.WaitForExit(600000))
			{
				throw new TimeoutException("WebView2 install took too long. Check the official installer window, finish it, then re-run FrostSetup.");
			}
			if (IsWebView2RuntimeInstalled())
			{
				return true;
			}
			MessageBox.Show("The WebView2 installer ran but the runtime still looks missing. This usually means you declined the UAC prompt or the installer was cancelled.\n\nInstall manually from https://go.microsoft.com/fwlink/p/?LinkId=2124703 (Evergreen Standalone Installer, x64) and re-run FrostSetup.", "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Exclamation);
			return false;
		}
		catch (Exception ex)
		{
			MessageBox.Show("Couldn't auto-install WebView2 Runtime: " + ex.Message + "\n\nInstall manually from https://go.microsoft.com/fwlink/p/?LinkId=2124703 (Evergreen Standalone Installer, x64) and re-run FrostSetup.", "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Hand);
			return false;
		}
		finally
		{
			if (text != null)
			{
				try
				{
					Directory.Delete(text, recursive: true);
				}
				catch
				{
				}
			}
		}
	}

	private static bool IsSignedByMicrosoft(string path)
	{
		try
		{
			using X509Certificate2 x509Certificate = new X509Certificate2(X509Certificate.CreateFromSignedFile(path));
			return (x509Certificate.Subject ?? "").IndexOf("Microsoft Corporation", StringComparison.OrdinalIgnoreCase) >= 0;
		}
		catch
		{
			return false;
		}
	}

	private static bool IsWebView2RuntimeInstalled()
	{
		try
		{
			return !string.IsNullOrWhiteSpace(CoreWebView2Environment.GetAvailableBrowserVersionString());
		}
		catch
		{
			return false;
		}
	}

	private static bool EnsureVCRedistInstalled()
	{
		if (IsVCRedistInstalled())
		{
			return true;
		}
		string text = null;
		try
		{
			text = Path.Combine(Path.GetTempPath(), "frost-vcr-" + Guid.NewGuid().ToString("N"));
			Directory.CreateDirectory(text);
			string text2 = Path.Combine(text, "vc_redist.x64.exe");
			using (HttpClient httpClient = new HttpClient
			{
				Timeout = TimeSpan.FromMinutes(5.0)
			})
			{
				byte[] result = httpClient.GetByteArrayAsync("https://aka.ms/vs/17/release/vc_redist.x64.exe").GetAwaiter().GetResult();
				File.WriteAllBytes(text2, result);
			}
			if (!IsSignedByMicrosoft(text2))
			{
				throw new InvalidOperationException("Downloaded Visual C++ installer is not signed by Microsoft  - refusing to run it. Install manually from https://aka.ms/vs/17/release/vc_redist.x64.exe.");
			}
			using Process process = Process.Start(new ProcessStartInfo(text2)
			{
				Arguments = "/install /passive /norestart",
				UseShellExecute = true,
				WindowStyle = ProcessWindowStyle.Normal
			});
			if (process == null)
			{
				throw new InvalidOperationException("Failed to launch the Visual C++ installer.");
			}
			if (!process.WaitForExit(600000))
			{
				throw new TimeoutException("Visual C++ install took too long. Finish the Microsoft installer window if it's still open, then re-run FrostSetup.");
			}
			int exitCode = process.ExitCode;
			if ((exitCode == 0 || exitCode == 1638 || exitCode == 3010) && IsVCRedistInstalled())
			{
				if (exitCode == 3010)
				{
					MessageBox.Show("Visual C++ Runtime installed. Windows wants a reboot to finish  - Frost may still work before that, but if it fails after this, reboot and re-run FrostSetup.", "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Asterisk);
				}
				return true;
			}
			MessageBox.Show($"Visual C++ Runtime still looks missing (installer exit code {exitCode}). Usually this means the UAC prompt was declined or the install was cancelled.\n\n" + "Install manually from https://aka.ms/vs/17/release/vc_redist.x64.exe and re-run FrostSetup.", "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Exclamation);
			return false;
		}
		catch (Exception ex)
		{
			MessageBox.Show("Couldn't auto-install Visual C++ Runtime: " + ex.Message + "\n\nInstall manually from https://aka.ms/vs/17/release/vc_redist.x64.exe and re-run FrostSetup.", "Frost Setup", MessageBoxButtons.OK, MessageBoxIcon.Hand);
			return false;
		}
		finally
		{
			if (text != null)
			{
				try
				{
					Directory.Delete(text, recursive: true);
				}
				catch
				{
				}
			}
		}
	}

	private static bool IsVCRedistInstalled()
	{
		try
		{
			using RegistryKey registryKey = Registry.LocalMachine.OpenSubKey("SOFTWARE\\Microsoft\\VisualStudio\\14.0\\VC\\Runtimes\\x64");
			if (registryKey == null)
			{
				return false;
			}
			return registryKey.GetValue("Installed") is int num && num == 1;
		}
		catch
		{
			return false;
		}
	}
}
