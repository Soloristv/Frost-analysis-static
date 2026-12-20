using System.Runtime.InteropServices;
using System.Text;

namespace FrostSetup;

[ComImport]
[Guid("000214F9-0000-0000-C000-000000000046")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IShellLinkW
{
	void GetPath([MarshalAs(UnmanagedType.LPWStr)] StringBuilder pszFile, int cch, nint pfd, int fFlags);

	void GetIDList(out nint ppidl);

	void SetIDList(nint pidl);

	void GetDescription([MarshalAs(UnmanagedType.LPWStr)] StringBuilder pszName, int cch);

	void SetDescription([MarshalAs(UnmanagedType.LPWStr)] string pszName);

	void GetWorkingDirectory([MarshalAs(UnmanagedType.LPWStr)] StringBuilder pszDir, int cch);

	void SetWorkingDirectory([MarshalAs(UnmanagedType.LPWStr)] string pszDir);

	void GetArguments([MarshalAs(UnmanagedType.LPWStr)] StringBuilder pszArgs, int cch);

	void SetArguments([MarshalAs(UnmanagedType.LPWStr)] string pszArgs);

	void GetHotkey(out short pwHotkey);

	void SetHotkey(short wHotkey);

	void GetShowCmd(out int piShowCmd);

	void SetShowCmd(int iShowCmd);

	void GetIconLocation([MarshalAs(UnmanagedType.LPWStr)] StringBuilder pszIconPath, int cch, out int piIcon);

	void SetIconLocation([MarshalAs(UnmanagedType.LPWStr)] string pszIconPath, int iIcon);

	void SetRelativePath([MarshalAs(UnmanagedType.LPWStr)] string pszPathRel, int dwReserved);

	void Resolve(nint hwnd, int fFlags);

	void SetPath([MarshalAs(UnmanagedType.LPWStr)] string pszFile);
}
