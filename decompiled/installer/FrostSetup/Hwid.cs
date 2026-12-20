using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using Microsoft.Win32;

namespace FrostSetup;

internal static class Hwid
{
	public static string Compute()
	{
		StringBuilder stringBuilder = new StringBuilder();
		try
		{
			using RegistryKey registryKey = RegistryKey.OpenBaseKey(RegistryHive.LocalMachine, RegistryView.Registry64).OpenSubKey("SOFTWARE\\Microsoft\\Cryptography");
			string value = registryKey?.GetValue("MachineGuid") as string;
			if (!string.IsNullOrEmpty(value))
			{
				stringBuilder.Append(value);
			}
		}
		catch
		{
		}
		stringBuilder.Append('|').Append(GetSystemDriveSerial());
		return Convert.ToHexString(SHA256.HashData(Encoding.UTF8.GetBytes(stringBuilder.ToString()))).ToLowerInvariant();
	}

	[DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
	private static extern bool GetVolumeInformationW(string rootPathName, StringBuilder volumeNameBuffer, int volumeNameSize, out uint volumeSerialNumber, out uint maximumComponentLength, out uint fileSystemFlags, StringBuilder fileSystemNameBuffer, int fileSystemNameSize);

	private static string GetSystemDriveSerial()
	{
		try
		{
			string text = Path.GetPathRoot(Environment.GetFolderPath(Environment.SpecialFolder.System)) ?? "C:\\";
			if (!text.EndsWith("\\"))
			{
				text += "\\";
			}
			if (GetVolumeInformationW(text, null, 0, out var volumeSerialNumber, out var _, out var _, null, 0))
			{
				return volumeSerialNumber.ToString("x8");
			}
		}
		catch
		{
		}
		return "0";
	}
}
