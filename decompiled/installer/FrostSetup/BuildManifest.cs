using System.Collections.Generic;
using System.IO;
using System.Text.Json;

namespace FrostSetup;

internal static class BuildManifest
{
	public const string FileName = "frost-build.json";

	private static bool SafeName(string s)
	{
		if (!string.IsNullOrWhiteSpace(s) && s.IndexOfAny(Path.GetInvalidFileNameChars()) < 0 && !s.Contains("..") && s.IndexOf('/') < 0)
		{
			return s.IndexOf('\\') < 0;
		}
		return false;
	}

	public static string[] ReadList(string buildDir, string key)
	{
		try
		{
			if (string.IsNullOrEmpty(buildDir))
			{
				return null;
			}
			string path = Path.Combine(buildDir, "frost-build.json");
			if (!File.Exists(path))
			{
				return null;
			}
			using JsonDocument jsonDocument = JsonDocument.Parse(File.ReadAllText(path));
			if (!jsonDocument.RootElement.TryGetProperty(key, out var value) || value.ValueKind != JsonValueKind.Array)
			{
				return null;
			}
			List<string> list = new List<string>();
			foreach (JsonElement item in value.EnumerateArray())
			{
				string text = item.GetString();
				if (SafeName(text))
				{
					list.Add(text.Trim());
				}
			}
			return (list.Count > 0) ? list.ToArray() : null;
		}
		catch
		{
			return null;
		}
	}
}
