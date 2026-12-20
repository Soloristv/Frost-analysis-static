using System;
using System.Security.Cryptography;
using System.Text;

namespace FrostSetup;

internal static class SessionCrypto
{
	private const string SessionInfo = "frost-session-v1";

	public static byte[] UnwrapBuildKey(string userKey, string hwid, string serverNonceB64, string wrapB64)
	{
		byte[] salt = Convert.FromBase64String(serverNonceB64);
		byte[] array = Convert.FromBase64String(wrapB64);
		byte[] key = HKDF.DeriveKey(ikm: Encoding.UTF8.GetBytes(userKey + "|" + hwid), hashAlgorithmName: HashAlgorithmName.SHA256, outputLength: 32, salt: salt, info: Encoding.UTF8.GetBytes("frost-session-v1"));
		if (array.Length < 16)
		{
			throw new InvalidOperationException("wrap too short");
		}
		byte[] array2 = new byte[array.Length - 16];
		byte[] array3 = new byte[16];
		Buffer.BlockCopy(array, 0, array2, 0, array2.Length);
		Buffer.BlockCopy(array, array2.Length, array3, 0, 16);
		using AesGcm aesGcm = new AesGcm(key, 16);
		byte[] array4 = new byte[array2.Length];
		aesGcm.Decrypt(new byte[12], array2, array3, array4);
		return array4;
	}

	public static byte[] DecryptBlob(byte[] blob, byte[] kBuild)
	{
		if (blob.Length < 28)
		{
			throw new InvalidOperationException("blob too short");
		}
		byte[] array = new byte[12];
		Buffer.BlockCopy(blob, 0, array, 0, 12);
		int num = blob.Length - 12 - 16;
		byte[] array2 = new byte[num];
		byte[] array3 = new byte[16];
		Buffer.BlockCopy(blob, 12, array2, 0, num);
		Buffer.BlockCopy(blob, 12 + num, array3, 0, 16);
		using AesGcm aesGcm = new AesGcm(kBuild, 16);
		byte[] array4 = new byte[num];
		aesGcm.Decrypt(array, array2, array3, array4);
		return array4;
	}
}
