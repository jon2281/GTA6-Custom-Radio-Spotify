// Spotify Preview 3 for Custom Radio 1.9.2. Unofficial local build.
// See SOURCE.txt for build instructions. Requires no network or elevation.
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.IO;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Windows.Forms;

public static class RadioUpdate
{
    public const string Original = "A41FD4230E2A7CC6B7F991A5DDD384E97918FFE9A6D2613EA7121945C79B12E0";
    public const string Enhanced = "9FA71CBBC884908C2264709D6D55F739B19E7C8BAC821694149F742A1034A54D";
    public const string Patch = "A6C655008EE90C943659F44CD6FB7552F7E703A40A7950F78063006639715156";
    public const string Name = "gta6-custom-radio.asi";
    const string Preset = "mode=wheel game_sound=1 mute_game_radio=1 silence_clone=1 spotify=1 spotify_player=app soloist_prepare_early=0 spotify_auto_car=1 spotify_keep_pause=0 play_outside_car=1 spotify_exit_y=1 spotify_follow_game_radio=1 spotify_parked_seconds=0 spotify_double_tap=0 outside_range=25 outside_volume=0.7 spotify_door_muffle=35 spotify_car_memory=1 spotify_dialogue_volume=25 spotify_call_volume=15 spotify_cutscene_volume=20 spotify_fade_ms=120 spotify_hold_ms=600 spotify_recovery_ms=900";

    [DllImport("msdelta.dll", CharSet=CharSet.Unicode, ExactSpelling=true, SetLastError=true)]
    [DefaultDllImportSearchPaths(DllImportSearchPath.System32)]
    static extern bool ApplyDeltaW(long flags, string source, string patch, string result);

    static void Check(bool ok, string message)
    {
        if (!ok) throw new InvalidDataException(message);
    }
    static void Plain(string path)
    {
        Check((File.GetAttributes(path) & FileAttributes.ReparsePoint) == 0,
            "Please select the physical installation. Linked files or folders are unsupported.");
    }
    static string Hash(Stream file)
    {
        using (SHA256 sha = SHA256.Create())
            return BitConverter.ToString(sha.ComputeHash(file)).Replace("-", "");
    }
    public static string Digest(string file)
    {
        using (FileStream f = File.OpenRead(file)) return Hash(f);
    }
    static string Settings(string file)
    {
        return Path.Combine(Path.GetDirectoryName(file), "gta6-custom-radio", "radio.ini");
    }
    static string BackupRoot(string file)
    {
        return Path.Combine(Directory.GetParent(Path.GetDirectoryName(file)).FullName,
                            "Spotify Preview 3 Backups");
    }
    public static bool IsEnhanced(string file)
    {
        string dir = Path.GetDirectoryName(file);
        Check(String.Equals(Path.GetFileName(file), Name, StringComparison.OrdinalIgnoreCase) &&
            String.Equals(Path.GetFileName(dir), "plugins", StringComparison.OrdinalIgnoreCase),
            "Choose plugins\\" + Name + " in your installed runner folder.");
        Check(File.Exists(Settings(file)), "Missing gta6-custom-radio\\radio.ini. Install the official v1.9.2 package first.");
        Plain(dir);
        Plain(file);
        Plain(Path.GetDirectoryName(Settings(file)));
        Plain(Settings(file));
        string hash = Digest(file);
        Check(hash == Original || hash == Enhanced,
            "This file does not match official Windows v1.9.2 or Preview 3 r3e. Restore a previous preview with its own Setup or reinstall the official v1.9.2 release first. No update was applied.");
        return hash == Enhanced;
    }

    // Match ASCII keys only, with a byte-preserving mapping for paths and comments.
    public static byte[] WithPreset(byte[] before)
    {
        Encoding bytes = Encoding.GetEncoding(28591);
        string text = bytes.GetString(before);
        Check(text.Length > 0 && text.IndexOf('\0') < 0, "Unrecognized radio.ini encoding. Choose plugin only.");
        string bom = text.StartsWith("\u00EF\u00BB\u00BF", StringComparison.Ordinal) ? text.Substring(0,3) : "";
        text = text.Substring(bom.Length);
        string eol = text.Contains("\r\n") ? "\r\n" : "\n";
        var values = new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase);
        var seen = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        foreach (string pair in Preset.Split(' ')) {
            string[] kv = pair.Split('=');
            values.Add(kv[0], kv[1]);
        }
        text = Regex.Replace(text, @"(?m)^([ \t]*([A-Za-z_]+)[ \t]*=[ \t]*)([^;#\r\n]*?)([ \t]*(?:[;#][^\r\n]*)?)(?=\r?$)",
            delegate(Match m) {
                string k = m.Groups[2].Value;
                string value;
                if (!values.TryGetValue(k, out value)) return m.Value;
                seen.Add(k);
                // The mod consumes the entire right hand side. Keep comments on their own line.
                string suffix = m.Groups[4].Value;
                if (suffix.Trim().Length > 0)
                    return suffix.TrimStart() + eol + m.Groups[1].Value + value;
                return m.Groups[1].Value + value + suffix;
            });
        Check(seen.Contains("mode") && seen.Contains("game_sound") && seen.Contains("spotify"),
            "Unrecognized radio.ini. Choose plugin only to preserve it.");
        if (!text.EndsWith("\n", StringComparison.Ordinal)) text += eol;
        foreach (var kv in values)
            if (!seen.Contains(kv.Key)) text += kv.Key + "=" + kv.Value + eol;
        return bytes.GetBytes(bom + text);
    }

    static string LastInstall(string file)
    {
        string root = BackupRoot(file);
        Check(Directory.Exists(root), "The original backup was not found. Restore from the official v1.9.2 release.");
        Plain(root);
        string[] dirs = Directory.GetDirectories(root, "Install-*");
        Array.Sort(dirs, StringComparer.Ordinal);
        Check(dirs.Length > 0, "No local installation backup found. Restore from the official v1.9.2 release.");
        string dir = dirs[dirs.Length-1];
        Plain(dir);
        string original = Path.Combine(dir, "plugin.asi.bak");
        Plain(original);
        Check(Digest(original) == Original, "The saved plugin failed verification. Restore from the official v1.9.2 release.");
        return dir;
    }

    static void CopyChecked(string from, string dest, string hash)
    {
        File.Copy(from, dest, false);
        Check(Digest(dest) == hash, "Copy verification failed. Check the installation folder.");
    }
    static void ExclusiveCheck(string path)
    {
        using (FileStream f = File.Open(path, FileMode.Open, FileAccess.ReadWrite, FileShare.None)) {}
    }
    static string TempName(string path)
    {
        return Path.Combine(Path.GetDirectoryName(path), "radio-" + Guid.NewGuid().ToString("N") + ".tmp");
    }
    static void Cleanup(string tmp)
    {
        try { if (File.Exists(tmp)) File.Delete(tmp); }
        catch (IOException) {} catch (UnauthorizedAccessException) {}
    }

    public static string Apply(string file, bool restore, bool changeSettings)
    {
        file = Path.GetFullPath(file);
        Check(IsEnhanced(file) == restore, "The installed version changed. Reopen setup.");
        string ini = Settings(file);
        string current = restore ? Enhanced : Original;
        string target = restore ? Original : Enhanced;
        string data = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "Spotify-Preview3.delta");
        string old = restore ? LastInstall(file) : null;
        string root = BackupRoot(file);
        string stamp = DateTime.UtcNow.ToString("yyyyMMdd-HHmmss-fffffff", System.Globalization.CultureInfo.InvariantCulture)
            + "-" + Guid.NewGuid().ToString("N").Substring(0,8);
        string backup = Path.Combine(root, (restore ? "Restore-" : "Install-") + stamp);
        string newPlugin = TempName(file);
        string newIni = TempName(ini);
        string saved = Path.Combine(backup, "plugin.asi.bak");
        string savedIni = Path.Combine(backup, "radio.ini.bak");
        string iniHash = Digest(ini);
        ExclusiveCheck(file);
        if (changeSettings) ExclusiveCheck(ini);
        try {
            if (restore) {
                CopyChecked(Path.Combine(old, "plugin.asi.bak"), newPlugin, Original);
            } else {
                Check(File.Exists(data), "Extract the whole ZIP. Spotify-Preview3.delta must be beside Setup.");
                Plain(data);
                using (var input = File.OpenRead(file))
                using (var patch = File.OpenRead(data)) {
                    Check(Hash(input) == Original && Hash(patch) == Patch, "Plugin or update data failed verification. Extract a fresh copy.");
                    if (!ApplyDeltaW(0, file, data, newPlugin))
                        throw new Win32Exception(Marshal.GetLastWin32Error());
                }
            }
            Check(Digest(newPlugin) == target, "The updated file failed verification.");
            if (changeSettings) {
                if (restore) {
                    string originalIni = Path.Combine(old, "radio.ini.bak");
                    string signature = Path.Combine(old, "settings.sha256");
                    Plain(originalIni);
                    Plain(signature);
                    CopyChecked(originalIni, newIni, File.ReadAllText(signature).Trim());
                } else {
                    File.WriteAllBytes(newIni, WithPreset(File.ReadAllBytes(ini)));
                }
            }
            Directory.CreateDirectory(root);
            Plain(root);
            Directory.CreateDirectory(backup);
            CopyChecked(file, saved, current);
            CopyChecked(ini, savedIni, iniHash);
            File.WriteAllText(Path.Combine(backup, "settings.sha256"), iniHash);
            Check(Digest(file) == current && Digest(ini) == iniHash, "Files changed during setup. Close the game and retry.");
            File.Replace(newPlugin, file, null);
            try {
                if (changeSettings) File.Replace(newIni, ini, null);
            } catch {
                try {
                    CopyChecked(saved, newPlugin, current);
                    File.Replace(newPlugin, file, null);
                } catch {
                    throw new IOException("Setup could not roll back. Recover the two original files from\r\n" + backup);
                }
                throw new IOException("Settings could not be replaced. The plugin was rolled back. Backup folder\r\n" + backup);
            }
            return backup;
        } finally {
            Cleanup(newPlugin);
            Cleanup(newIni);
        }
    }
}

internal static class SetupUI
{
    const string Title = "Spotify Preview 3 r3e  |  Custom Radio 1.9.2";
    static Label Note(string text, int x, int y, int w, int h)
    {
        var label = new Label { Text = text, Location = new Point(x,y), Size = new Size(w,h), UseMnemonic = false };
        return label;
    }
    [STAThread] static void Main()
    {
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        try {
            string file;
            using (var picker = new OpenFileDialog()) {
                picker.Title = "Close the game, then select the installed radio plugin in your runner's plugins folder";
                picker.Filter = "Custom Radio 1.9.2 (gta6-custom-radio.asi)|gta6-custom-radio.asi";
                picker.CheckFileExists = true;
                picker.Multiselect = false;
                picker.RestoreDirectory = true;
                if (picker.ShowDialog() != DialogResult.OK) return;
                file = picker.FileName;
            }
            bool undo = RadioUpdate.IsEnhanced(file);
            bool useSettings;
            using (var form = new Form()) {
                form.Text = Title;
                form.Font = new Font("Segoe UI", 10);
                form.ClientSize = new Size(550, 425);
                form.StartPosition = FormStartPosition.CenterScreen;
                form.FormBorderStyle = FormBorderStyle.FixedDialog;
                form.MaximizeBox = form.MinimizeBox = form.ShowIcon = false;
                form.BackColor = Color.White;
                var head = Note(undo ? "Restore Custom Radio 1.9.2" : "Install Spotify Preview 3 r3e",22,16,508,38);
                head.Font = new Font("Segoe UI",18,FontStyle.Bold);
                head.ForeColor = Color.FromArgb(20,78,76);
                form.Controls.Add(head);
                form.Controls.Add(Note(undo ? "Preview 3 r3e verified. Close your game before restoring." :
                    "Official v1.9.2 verified. Close your game before updating.",24,60,502,25));
                form.Controls.Add(new TextBox { Text = file, Location = new Point(24,90), Size = new Size(502,48),
                    ReadOnly = true, Multiline = true, ScrollBars = ScrollBars.Vertical, TabStop = false });
                var option = new CheckBox { Checked = !undo, Location = new Point(24,153), Size = new Size(502,26),
                    Text = undo ? "Also restore radio.ini from before installation" : "Set up Spotify desktop with game audio" };
                form.Controls.Add(option);
                var detail = Note(undo ?
                    "Leave unchecked to keep today's settings. Checking this replaces the entire radio.ini with your earlier copy." :
                    "Tune to Custom to hear Spotify through the game. Follow car radio power starts on. Turn it off in Playback to try the parked fade or Direct. Uncheck to keep your radio.ini.",24,185,502,85);
                form.Controls.Add(detail);
                form.Controls.Add(Note("Setup works offline and saves the plugin and radio.ini in Spotify Preview 3 Backups beside the plugins folder.",24,287,502,67));
                var cancel = new Button { Text = "Cancel", DialogResult = DialogResult.Cancel, Location = new Point(287,366), Size = new Size(102,35) };
                var apply = new Button { Text = undo ? "Restore" : "Install", DialogResult = DialogResult.OK,
                    Location = new Point(399,366), Size = new Size(127,35), BackColor = Color.FromArgb(20,88,77),
                    ForeColor = Color.White, FlatStyle = FlatStyle.Flat };
                form.Controls.AddRange(new Control[] {cancel,apply});
                form.CancelButton = cancel;
                form.AcceptButton = apply;
                form.ActiveControl = cancel;
                if (form.ShowDialog() != DialogResult.OK) return;
                useSettings = option.Checked;
            }
            if (!undo && useSettings) {
                string assets = Path.Combine(Path.GetDirectoryName(file), "gta6-custom-radio");
                if (!File.Exists(Path.Combine(assets, "custom-index.lsix")))
                    throw new IOException("Game audio needs custom-index.lsix beside radio.ini. Restore it from official v1.9.2 or uncheck the preset to install just the plugin.");
            }
            string backup = RadioUpdate.Apply(file, undo, useSettings);
            string result = undo ? "The original radio plugin is restored." :
                "Preview 3 r3e is installed. Start Spotify desktop and the game. Tune to Custom and choose Spotify.\r\n\r\nChange Use game audio in Playback and restart the game to switch between game audio and Direct.";
            if (!useSettings) result += "\r\nYour current radio.ini was preserved.";
            MessageBox.Show(result + "\r\n\r\nBackup saved in\r\n" + backup, Title, MessageBoxButtons.OK, MessageBoxIcon.Information);
        } catch (Exception e) {
            MessageBox.Show("Setup could not finish.\r\n\r\n" + e.Message +
                "\r\n\r\nClose the game and check START HERE.txt.", Title, MessageBoxButtons.OK, MessageBoxIcon.Warning);
        }
    }
}
