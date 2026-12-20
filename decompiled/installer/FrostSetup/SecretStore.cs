using System.IO;
using System.Security.Cryptography;
using System.Text;

namespace FrostSetup;

internal static class SecretStore
{
	private static string Path()
	{
		return System.IO.Path.Combine(Installer.InstallDir(), ".key");
	}

	public static void SaveKey(string key)
	{
		try
		{
			Directory.CreateDirectory(Installer.InstallDir());
			byte[] bytes = ProtectedData.Protect(Encoding.UTF8.GetBytes(key), null, DataProtectionScope.CurrentUser);
			File.WriteAllBytes(Path(), bytes);
		}
		catch
		{
		}
	}

	public static string LoadKey()
	{
		try
		{
			string path = Path();
			if (!File.Exists(path))
			{
				return null;
			}
			byte[] bytes = ProtectedData.Unprotect(File.ReadAllBytes(path), null, DataProtectionScope.CurrentUser);
			return Encoding.UTF8.GetString(bytes);
		}
		catch
		{
			return null;
		}
	}

	public static void Clear()
	{
		try
		{
			File.Delete(Path());
		}
		catch
		{
		}
	}
}
