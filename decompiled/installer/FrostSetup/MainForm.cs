using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text.Json;
using System.Threading.Tasks;
using System.Windows.Forms;
using Microsoft.Web.WebView2.Core;
using Microsoft.Web.WebView2.WinForms;

namespace FrostSetup;

public class MainForm : Form
{
	private readonly WebView2 _web = new WebView2();

	private const int DWMWA_WINDOW_CORNER_PREFERENCE = 33;

	private const int DWMWCP_ROUND = 2;

	[DllImport("dwmapi.dll")]
	private static extern int DwmSetWindowAttribute(nint hwnd, int attr, ref int value, int size);

	protected override void OnHandleCreated(EventArgs e)
	{
		base.OnHandleCreated(e);
		try
		{
			int value = 2;
			DwmSetWindowAttribute(Handle, 33, ref value, 4);
		}
		catch
		{
		}
	}

	public MainForm()
	{
		Text = "Frost Setup";
		FormBorderStyle = FormBorderStyle.None;
		StartPosition = FormStartPosition.CenterScreen;
		AutoScaleMode = AutoScaleMode.Dpi;
		MinimumSize = new Size(880, 520);
		Size = new Size(880, 520);
		BackColor = Color.FromArgb(227, 236, 255);
		try
		{
			string text = Assembly.GetExecutingAssembly().Location;
			if (string.IsNullOrEmpty(text) || !File.Exists(text))
			{
				text = Environment.ProcessPath;
			}
			if (!string.IsNullOrEmpty(text) && File.Exists(text))
			{
				Icon = System.Drawing.Icon.ExtractAssociatedIcon(text);
			}
		}
		catch
		{
		}
		_web.Dock = DockStyle.Fill;
		_web.DefaultBackgroundColor = Color.FromArgb(227, 236, 255);
		Controls.Add(_web);
		Load += async (object? _, EventArgs __) =>
		{
			await Init();
		};
	}

	private async Task Init()
	{
		string text = Path.Combine(Path.GetTempPath(), "FrostSetup-WV2");
		Directory.CreateDirectory(text);
		CoreWebView2Environment environment = await CoreWebView2Environment.CreateAsync(null, text);
		await _web.EnsureCoreWebView2Async(environment);
		_web.CoreWebView2.SetVirtualHostNameToFolderMapping("setup.ui.local", ExtractUiToTemp(), CoreWebView2HostResourceAccessKind.Allow);
		_web.CoreWebView2.WebMessageReceived += OnMessage;
		_web.CoreWebView2.Settings.AreDevToolsEnabled = false;
		_web.CoreWebView2.Settings.AreDefaultContextMenusEnabled = false;
		_web.CoreWebView2.Settings.IsStatusBarEnabled = false;
		_web.CoreWebView2.Navigate("https://setup.ui.local/index.html");
	}

	private string ExtractUiToTemp()
	{
		string text = Path.Combine(Path.GetTempPath(), "FrostSetup-UI-" + Guid.NewGuid().ToString("N"));
		Directory.CreateDirectory(text);
		Assembly executingAssembly = Assembly.GetExecutingAssembly();
		string[] manifestResourceNames = executingAssembly.GetManifestResourceNames();
		foreach (string text2 in manifestResourceNames)
		{
			string text3 = ".ui.";
			int num = text2.IndexOf(text3, StringComparison.Ordinal);
			if (num < 0)
			{
				continue;
			}
			string path = text2.Substring(num + text3.Length);
			using Stream stream = executingAssembly.GetManifestResourceStream(text2);
			if (stream != null)
			{
				using FileStream destination = File.Create(Path.Combine(text, path));
				stream.CopyTo(destination);
			}
		}
		return text;
	}

	private void OnMessage(object sender, CoreWebView2WebMessageReceivedEventArgs e)
	{
		try
		{
			using JsonDocument jsonDocument = JsonDocument.Parse(e.TryGetWebMessageAsString());
			if (!jsonDocument.RootElement.TryGetProperty("type", out var value))
			{
				return;
			}
			string text = value.GetString();
			if (text == null)
			{
				return;
			}
			switch (text.Length)
			{
			case 5:
				switch (text[2])
				{
				default:
					return;
				case 't':
					break;
				case 'o':
					if (text == "close")
					{
						BeginInvoke(Close);
					}
					return;
				case 'a':
					if (!(text == "ready"))
					{
						return;
					}
					try
					{
						string text2 = Installer.InstallDir();
						string b = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "Frost");
						if (!string.Equals(text2, b, StringComparison.OrdinalIgnoreCase))
						{
							PostPath(text2);
						}
					}
					catch
					{
					}
					if (Program.ForceRepair || Installer.IsInstalled())
					{
						StartInstall();
					}
					return;
				}
				if (!(text == "retry"))
				{
					break;
				}
				goto IL_0182;
			case 4:
				switch (text[0])
				{
				case 'd':
					if (text == "drag")
					{
					}
					break;
				case 'c':
					if (text == "copy")
					{
					}
					break;
				}
				break;
			case 7:
				if (!(text == "install"))
				{
					break;
				}
				goto IL_0182;
			case 11:
				if (!(text == "retry-clean"))
				{
					break;
				}
				Task.Run(() =>
				{
					try
					{
						Preflight.DeepClean();
					}
					catch
					{
					}
					BeginInvoke(StartInstall);
				});
				break;
			case 6:
				if (text == "launch")
				{
					StartLaunchAndWatch();
				}
				break;
			case 8:
				if (text == "minimize")
				{
					BeginInvoke(() =>
					{
						WindowState = FormWindowState.Minimized;
					});
				}
				break;
			case 9:
				if (text == "pick-path")
				{
					BeginInvoke(PickPath);
				}
				break;
			case 10:
				break;
				IL_0182:
				StartInstall();
				break;
			}
		}
		catch
		{
		}
	}

	private void Post(string json)
	{
		if (InvokeRequired)
		{
			BeginInvoke(new Action<string>(Post), json);
			return;
		}
		try
		{
			_web.CoreWebView2?.PostWebMessageAsString(json);
		}
		catch
		{
		}
	}

	private void PostPath(string dir)
	{
		Post("{\"type\":\"path\",\"text\":" + JsonSerializer.Serialize(dir) + "}");
	}

	private void PickPath()
	{
		try
		{
			using FolderBrowserDialog folderBrowserDialog = new FolderBrowserDialog
			{
				Description = "Choose where to install Frost",
				UseDescriptionForTitle = true,
				ShowNewFolderButton = true
			};
			try
			{
				folderBrowserDialog.SelectedPath = Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
			}
			catch
			{
			}
			if (folderBrowserDialog.ShowDialog(this) == DialogResult.OK && !string.IsNullOrWhiteSpace(folderBrowserDialog.SelectedPath))
			{
				Installer.SetCustomRoot(Path.Combine(folderBrowserDialog.SelectedPath, "Frost"));
				PostPath(Installer.InstallDir());
			}
		}
		catch
		{
		}
	}

	private void StartInstall()
	{
		Task.Run(async () =>
		{
			await Api.Install(Post, () =>
			{
				Post("{\"type\":\"done\"}");
			}, (Process p) =>
			{
				AttachWatcherAsync(p);
			}, 0, Program.ForceRepair);
		});
	}

	private void StartLaunchAndWatch()
	{
		Task.Run(async () =>
		{
			Process launched;
			try
			{
				launched = Installer.LaunchFrost();
			}
			catch
			{
				try
				{
					BeginInvoke(Close);
					return;
				}
				catch
				{
					return;
				}
			}
			await AttachWatcherAsync(launched);
		});
	}

	private async Task AttachWatcherAsync(Process launched)
	{
		Process frost = launched;
		if (frost == null)
		{
			for (int i = 0; i < 25; i++)
			{
				if (frost != null)
				{
					break;
				}
				try
				{
					frost = Process.GetProcessesByName("Frost").FirstOrDefault();
				}
				catch
				{
				}
				if (frost == null)
				{
					await Task.Delay(200);
				}
			}
		}
		if (frost == null)
		{
			try
			{
				BeginInvoke(Close);
				return;
			}
			catch
			{
				return;
			}
		}
		try
		{
			BeginInvoke(() =>
			{
				Hide();
				ShowInTaskbar = false;
				WindowState = FormWindowState.Minimized;
			});
		}
		catch
		{
		}
		try
		{
			await Watcher.RunUntilFrostExits(Installer.ActiveBuildDir() ?? Installer.InstallDir(), frost);
		}
		catch
		{
		}
		try
		{
			frost.Dispose();
		}
		catch
		{
		}
		try
		{
			BeginInvoke(Close);
		}
		catch
		{
		}
	}
}
