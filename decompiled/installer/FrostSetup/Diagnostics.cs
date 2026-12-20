using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.ComTypes;
using System.Text;

namespace FrostSetup;

internal static class Diagnostics
{
	[StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
	private struct RM_UNIQUE_PROCESS
	{
		public int dwProcessId;

		public FILETIME ProcessStartTime;
	}

	[StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
	private struct RM_PROCESS_INFO
	{
		public RM_UNIQUE_PROCESS Process;

		[MarshalAs(UnmanagedType.ByValTStr, SizeConst = 256)]
		public string strAppName;

		[MarshalAs(UnmanagedType.ByValTStr, SizeConst = 64)]
		public string strServiceShortName;

		public int ApplicationType;

		public uint AppStatus;

		public uint TSSessionId;

		[MarshalAs(UnmanagedType.Bool)]
		public bool bRestartable;
	}

	public readonly record struct Blocker(int Pid, string AppName, bool Restartable);

	private const int CCH_RM_MAX_APP_NAME = 255;

	private const int CCH_RM_MAX_SVC_NAME = 63;

	private const uint RM_REBOOT_REASON_NONE = 0u;

	private static readonly HashSet<string> SystemProcesses = new HashSet<string>(StringComparer.OrdinalIgnoreCase)
	{
		"XtaCache", "XtaCache.exe", "explorer", "explorer.exe", "SearchIndexer", "SearchIndexer.exe", "MsMpEng", "MsMpEng.exe", "svchost", "svchost.exe",
		"csrss", "csrss.exe", "dwm", "dwm.exe", "SecurityHealthService", "SecurityHealthService.exe", "antimalware service executable"
	};

	[DllImport("rstrtmgr.dll", CharSet = CharSet.Unicode)]
	private static extern int RmStartSession(out uint pSessionHandle, int dwSessionFlags, StringBuilder strSessionKey);

	[DllImport("rstrtmgr.dll")]
	private static extern int RmEndSession(uint pSessionHandle);

	[DllImport("rstrtmgr.dll", CharSet = CharSet.Unicode)]
	private static extern int RmRegisterResources(uint pSessionHandle, uint nFiles, string[] rgsFilenames, uint nApplications, [In] RM_UNIQUE_PROCESS[] rgApplications, uint nServices, string[] rgsServiceNames);

	[DllImport("rstrtmgr.dll")]
	private static extern int RmGetList(uint dwSessionHandle, out uint pnProcInfoNeeded, ref uint pnProcInfo, [In][Out] RM_PROCESS_INFO[] rgAffectedApps, ref uint lpdwRebootReasons);

	public static List<Blocker> WhoHas(IEnumerable<string> paths)
	{
		List<Blocker> list = new List<Blocker>();
		List<string> list2 = new List<string>(paths);
		if (list2.Count == 0)
		{
			return list;
		}
		StringBuilder strSessionKey = new StringBuilder(Guid.NewGuid().ToString());
		uint pSessionHandle = 0u;
		if (RmStartSession(out pSessionHandle, 0, strSessionKey) != 0)
		{
			return list;
		}
		try
		{
			if (RmRegisterResources(pSessionHandle, (uint)list2.Count, list2.ToArray(), 0u, null, 0u, null) != 0)
			{
				return list;
			}
			uint pnProcInfoNeeded = 0u;
			uint pnProcInfo = 0u;
			uint lpdwRebootReasons = 0u;
			int num = RmGetList(pSessionHandle, out pnProcInfoNeeded, ref pnProcInfo, null, ref lpdwRebootReasons);
			if (num == 0 || pnProcInfoNeeded == 0)
			{
				return list;
			}
			if (num != 234)
			{
				return list;
			}
			RM_PROCESS_INFO[] array = new RM_PROCESS_INFO[pnProcInfoNeeded];
			pnProcInfo = pnProcInfoNeeded;
			if (RmGetList(pSessionHandle, out pnProcInfoNeeded, ref pnProcInfo, array, ref lpdwRebootReasons) != 0)
			{
				return list;
			}
			HashSet<int> hashSet = new HashSet<int>();
			for (int i = 0; i < pnProcInfo; i++)
			{
				if (hashSet.Add(array[i].Process.dwProcessId))
				{
					list.Add(new Blocker(array[i].Process.dwProcessId, array[i].strAppName ?? "", array[i].bRestartable));
				}
			}
		}
		catch
		{
		}
		finally
		{
			try
			{
				RmEndSession(pSessionHandle);
			}
			catch
			{
			}
		}
		return list;
	}

	private static bool IsSystemProcess(string appName)
	{
		if (string.IsNullOrEmpty(appName))
		{
			return false;
		}
		if (SystemProcesses.Contains(appName))
		{
			return true;
		}
		string text = appName;
		int num = text.LastIndexOfAny(new char[2] { '\\', '/' });
		if (num >= 0)
		{
			text = text.Substring(num + 1);
		}
		return SystemProcesses.Contains(text);
	}

	public static string DescribeBlockers(IEnumerable<string> paths)
	{
		try
		{
			List<Blocker> list = WhoHas(paths);
			if (list.Count == 0)
			{
				return "";
			}
			List<string> list2 = new List<string>();
			foreach (Blocker item2 in list)
			{
				if (!IsSystemProcess(item2.AppName))
				{
					string item = (string.IsNullOrEmpty(item2.AppName) ? $"PID {item2.Pid}" : item2.AppName);
					if (!list2.Contains(item))
					{
						list2.Add(item);
					}
					if (list2.Count >= 3)
					{
						break;
					}
				}
			}
			return string.Join(", ", list2);
		}
		catch
		{
			return "";
		}
	}
}
