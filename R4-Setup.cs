// R4 Preview for Custom Radio 1.9.2. See Source/SOURCE.txt.
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.IO;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Windows.Forms;

// Lossless transform for 48 kHz signed 16-bit mono. We store every even
// sample and a prediction error for each odd sample. Splitting the error's
// high and low bytes makes these speech clips much smaller in a normal ZIP.
// All arithmetic is integer-only and reversible modulo 65536. The installer
// also verifies each reconstructed file against the original digest.
public static class RadioPcm {
    // Symmetric, 32-tap sinc midpoint predictor with Kaiser window (beta 8), Q20.
    static readonly int[] taps = {-50,229,-616,1338,-2563,4500,-7412,11626,-17566,25828,-37339,53766,-78621,121056,-214837,664950};
    static int Mid(short[] samples,int j) {
        long s=524288;
        for(int k=0;k<16;++k) s+=(long)taps[k]*(samples[j-15+k]+samples[j+16-k]);
        return (int)(s>>20);
    }
    static int PackWord(int value) {
        int n=unchecked((short)value);
        return (n<<1)^(n>>15);
    }
    static int UnpackWord(int n) {return (n>>1)^-(n&1);}
    static int Count(byte[] data) {
        if(data.Length<4800 || data.Length>1152000 || (data.Length&1)!=0)
            throw new System.IO.InvalidDataException("Invalid voice clip length.");
        return data.Length/2;
    }
    public static byte[] Pack(byte[] raw) {
        int count=Count(raw),n=(count+1)/2,m=count/2;
        var samples=new short[n+32];
        var pcm=new short[count];
        System.Buffer.BlockCopy(raw,0,pcm,0,raw.Length);
        var bytes=new byte[raw.Length];
        for(int i=0;i<n;++i) {
            samples[i+15]=pcm[i*2];
            int diff=PackWord(samples[i+15]-samples[i+14]);
            bytes[i]=(byte)(diff&255);
            bytes[n+i]=(byte)(diff>>8);
        }
        for(int i=0;i<m;++i) {
            int error=PackWord(pcm[i*2+1]-Mid(samples,i+15));
            bytes[2*n+i]=(byte)(error&255);
            bytes[2*n+m+i]=(byte)(error>>8);
        }
        return bytes;
    }
    public static byte[] Unpack(byte[] bytes) {
        int count=Count(bytes),n=(count+1)/2,m=count/2;
        var samples=new short[n+32];
        var pcm=new short[count];
        for(int i=0;i<n;++i) {
            int diff=UnpackWord(bytes[i]|(bytes[n+i]<<8));
            samples[i+15]=pcm[i*2]=unchecked((short)(diff+samples[i+14]));
        }
        for(int i=0;i<m;++i) {
            int error=UnpackWord(bytes[2*n+i]|(bytes[2*n+m+i]<<8));
            pcm[i*2+1]=unchecked((short)(error+Mid(samples,i+15)));
        }
        var raw=new byte[bytes.Length];
        System.Buffer.BlockCopy(pcm,0,raw,0,bytes.Length);
        return raw;
    }
}


public static class RadioUpdate
{
    public const string Original = "A41FD4230E2A7CC6B7F991A5DDD384E97918FFE9A6D2613EA7121945C79B12E0";
    public const string Enhanced = "38307998F60214F9BB62C23B6AFC9B9BA1E3A6703B76D3FB8671B2D8992BFA47";
    const string DeltaHash = "4DCC5E900AE9E6EB40ABAEA669CEAE77E61B83FDA5386745EFD5E31E19EEB125";
    const string ManifestHash = "107092B32455244F26841FA7110BC3A57870CFE57974F88CA8F303226C88A570";
    public const int ClipCount = 206;
    public const string Name = "gta6-custom-radio.asi";
    public const string LinkName = "YouTube Music - Radio R4.lnk";
    const string Marker = ".r4-owner";
    static string Here { get { return Path.GetDirectoryName(typeof(RadioUpdate).Assembly.Location); } }

    [DllImport("msdelta.dll", CharSet=CharSet.Unicode, ExactSpelling=true, SetLastError=true)]
    [DefaultDllImportSearchPaths(DllImportSearchPath.System32)]
    static extern bool ApplyDeltaW(long flags, string source, string patch, string result);

    static void Require(bool condition, string error) {
        if (!condition) throw new InvalidDataException(error);
    }
    static void Plain(string path) {
        Require((File.GetAttributes(path) & FileAttributes.ReparsePoint) == 0,
                "Use the physical files and folders. Linked files or folders are unsupported.");
    }
    static void PlainTree(string directory) {
        for (var d = new DirectoryInfo(directory); d != null; d = d.Parent) Plain(d.FullName);
    }
    public static string Digest(string path) {
        Plain(path);
        using (var file = File.OpenRead(path))
        using (var sha = SHA256.Create())
            return BitConverter.ToString(sha.ComputeHash(file)).Replace("-", "");
    }
    static void Verify(string path, string hash) {
        Require(Digest(path) == hash, "Verification failed for " + Path.GetFileName(path) + ".");
    }
    static void Copy(string from, string to, string hash) {
        Plain(from);
        File.Copy(from, to, false);
        Verify(to, hash);
    }
    static string Data(string file) {
        return Path.Combine(Path.GetDirectoryName(file), "gta6-custom-radio");
    }
    static void Unused(string path) {
        Require(!Directory.Exists(path) && !File.Exists(path), "Path already in use. No overwrite allowed.\r\n"+path);
    }
    static void WriteNew(string path, string content) {
        using (var output = new FileStream(path, FileMode.CreateNew, FileAccess.Write, FileShare.None))
        using (var writer = new StreamWriter(output, new UTF8Encoding(false))) writer.WriteLine(content);
    }
    public static bool IsEnhanced(string file) {
        file = Path.GetFullPath(file);
        Require(String.Equals(Path.GetFileName(file), Name, StringComparison.OrdinalIgnoreCase)
            && String.Equals(Path.GetFileName(Path.GetDirectoryName(file)), "plugins", StringComparison.OrdinalIgnoreCase),
            "Select the installed plugins\\" + Name + ".");
        PlainTree(Data(file));
        Plain(Path.Combine(Data(file),"radio.ini"));
        string digest = Digest(file);
        Require(digest == Original || digest == Enhanced,
            "Expected the official Windows 1.9.2 plugin or this R4 build. Restore any older preview using its own setup first.");
        return digest == Enhanced;
    }
    static void Stage(string pending) {
        var manifest = Path.Combine(Here, "Assets.sha256");
        var source = Path.Combine(Here, "dj-r4");
        Verify(manifest, ManifestHash);
        Plain(source);
        Unused(pending);
        Directory.CreateDirectory(pending);
        foreach (string folder in new[]{"male", "female", "local"}) {
            Plain(Path.Combine(source,folder));
            Directory.CreateDirectory(Path.Combine(pending,folder));
        }
        // The digest binds the exact allowlist and contents. Never copy user-created files.
        var seen = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        int clips = 0;
        foreach (var line in File.ReadAllLines(manifest)) {
            var m = Regex.Match(line, @"^([A-F0-9]{64})  ([A-F0-9]{64})  ((?:male|female)/(?:general|news)-[0-9]{3}\.pcm|local/local-[0-9]{3}\.pcm|CREDITS\.txt|RadioWeb\.exe)$");
            Require(m.Success, "Invalid radio asset manifest.");
            var path = m.Groups[3].Value;
            Require(seen.Add(path), "Duplicate asset path.");
            if (path.EndsWith(".pcm")) {
                clips++;
                string packed=Path.ChangeExtension(Path.Combine(source,path),".r4p");
                string dest=Path.Combine(pending,path);
                Verify(packed,m.Groups[1].Value);
                var pcm=RadioPcm.Unpack(File.ReadAllBytes(packed));
                using(var output=new FileStream(dest,FileMode.CreateNew,FileAccess.Write,FileShare.None)) output.Write(pcm,0,pcm.Length);
                Verify(dest,m.Groups[2].Value);
            } else Copy(Path.Combine(source,path), Path.Combine(pending,path), m.Groups[1].Value);
        }
        Require(clips == ClipCount && seen.Contains("RadioWeb.exe"), "The voice banks or web player launcher are missing.");
    }
    // The ZIP contains a small helper that opens the official Google site in a dedicated Chrome profile.
    // Never overwrite an existing link. Never copy or remove browser profiles.
    static void Link(string dest, string app, string record) {
        Unused(dest);
        string temporary = Path.Combine(Path.GetDirectoryName(dest), "Radio-" + Guid.NewGuid().ToString("N") + ".lnk");
        Unused(temporary);
        dynamic shell = Activator.CreateInstance(Type.GetTypeFromProgID("WScript.Shell",true));
        dynamic shortcut = shell.CreateShortcut(temporary);
        shortcut.TargetPath = app;
        shortcut.WorkingDirectory = Path.GetDirectoryName(app);
        shortcut.Description = "YouTube Music for Custom Radio R4";
        shortcut.Save();
        try {
            WriteNew(record,Digest(temporary));
            File.Move(temporary,dest);
        } finally {
            if (File.Exists(temporary)) File.Delete(temporary);
        }
    }
    public static string Apply(string file, bool restore, bool shortcut, string desktop, out string note) {
        note = "";
        file = Path.GetFullPath(file);
        Require(IsEnhanced(file)==restore, "Plugin changed during setup. Close the game and reopen setup.");
        var data = Data(file);
        var ini = Path.Combine(data,"radio.ini");
        var voices = Path.Combine(data,"dj-r4");
        var root = Path.Combine(Directory.GetParent(Path.GetDirectoryName(file)).FullName,"Custom Radio R4 Backups");
        var stamp = (restore ? "Restore-" : "Install-") + DateTime.UtcNow.ToString("yyyyMMdd-HHmmss",
            System.Globalization.CultureInfo.InvariantCulture) + "-" + Guid.NewGuid().ToString("N");
        var backup = Path.Combine(root,stamp);
        var previous = "";
        var current = restore ? Enhanced : Original;
        var target = restore ? Original : Enhanced;
        string iniHash = Digest(ini);
        using (File.Open(file,FileMode.Open,FileAccess.ReadWrite,FileShare.None)) {}
        if (restore) {
            Plain(voices);
            var marker = Path.Combine(voices,Marker);
            Plain(marker);
            string group = File.ReadAllText(marker).Trim();
            Require(Regex.IsMatch(group,@"^Install-[0-9]{8}-[0-9]{6}-[0-9a-f]{32}$"), "Unrecognized R4 folder. Restore manually.");
            previous = Path.Combine(root,group);
            PlainTree(previous);
            Verify(Path.Combine(previous,"plugin.asi.bak"),Original);
            Require(Digest(marker) == Digest(Path.Combine(previous,"owner.txt")), "R4 backup belongs to a different installation.");
        } else {
            Unused(voices);
            Verify(Path.Combine(Here,"Radio-R4.delta"),DeltaHash);
            Verify(Path.Combine(Here,"Assets.sha256"),ManifestHash);
        }
        Directory.CreateDirectory(root);
        PlainTree(root);
        Unused(backup);
        Directory.CreateDirectory(backup);
        Plain(backup);
        var candidate=Path.Combine(backup,"next.asi.tmp");
        var pending=Path.Combine(backup,"dj-r4");
        Copy(file,Path.Combine(backup,"plugin.asi.bak"),current);
        Copy(ini,Path.Combine(backup,"radio.ini.bak"),iniHash);
        if (restore) Copy(Path.Combine(previous,"plugin.asi.bak"),candidate,Original);
        else {
            Stage(pending);
            WriteNew(Path.Combine(backup,"owner.txt"),stamp);
            File.Copy(Path.Combine(backup,"owner.txt"),Path.Combine(pending,Marker),false);
            var delta=Path.Combine(Here,"Radio-R4.delta");
            using (File.OpenRead(delta)) {
                Verify(delta,DeltaHash);
                if(!ApplyDeltaW(0,file,delta,candidate))throw new Win32Exception(Marshal.GetLastWin32Error());
            }
        }
        Verify(candidate,target);
        Verify(file,current);
        Verify(ini,iniHash);
        // Both paths are on the install volume. Roll back the folder move if
        // Windows rejects the ASI replacement, e.g. the user just opened the game.
        string a=restore?voices:pending,b=restore?pending:voices;
        Directory.Move(a,b);
        try { File.Replace(candidate,file,null); }
        catch {
            try { Directory.Move(b,a); }
            catch { throw new IOException("Could not restore the asset folder. Recover the previous files from\r\n"+backup); }
            throw;
        }
        try {
            var dest=Path.Combine(desktop,LinkName);
            if (restore) {
                string record=Path.Combine(previous,"shortcut.sha256");
                if(File.Exists(record) && File.Exists(dest)) {
                    Plain(record);
                    if(Digest(dest)==File.ReadAllText(record).Trim()) {
                        File.Move(dest,Path.Combine(backup,LinkName));
                        note="The shortcut was moved into the restore backup.";
                    } else note="The edited shortcut was left in place.";
                }
            } else if(shortcut) {
                Link(dest,Path.Combine(voices,"RadioWeb.exe"),Path.Combine(backup,"shortcut.sha256"));
                note="The YouTube Music shortcut is on your desktop.";
            }
        } catch (Exception e) {
            note="Radio files updated. The desktop shortcut could not be changed. "+e.Message;
        }
        return backup;
    }
}

internal static class SetupUI {
    [STAThread] static void Main() {
        const string title = "Custom Radio | R4 Preview";
        Application.EnableVisualStyles();
        try {
            string path;
            using(var dlg = new OpenFileDialog()) {
                dlg.Title = "Close the game and select the installed Custom Radio plugin";
                dlg.Filter = "Custom Radio 1.9.2 (gta6-custom-radio.asi)|gta6-custom-radio.asi";
                if(dlg.ShowDialog()!=DialogResult.OK)return;
                path=dlg.FileName;
            }
            bool restore=RadioUpdate.IsEnhanced(path);
            string action=restore ? "Restore the original 1.9.2 plugin and move the R4 voices into the restore backup?" :
                "Install R4 Preview for Custom Radio 1.9.2 with two DJ voices and local reports?";
            if(MessageBox.Show(action+"\r\n\r\n"+path+"\r\n\r\nClose the game and launcher first. Setup backs up both files and preserves your current radio.ini.",
                 title,MessageBoxButtons.OKCancel,MessageBoxIcon.Question,MessageBoxDefaultButton.Button2)!=DialogResult.OK)return;
            bool shortcut=false;
            if(!restore) {
                var choice=MessageBox.Show("Create a YouTube Music shortcut on the desktop?\r\n\r\nIt opens music.youtube.com in a dedicated Chrome profile. You can also open RadioWeb.exe from the dj-r4 folder later.",
                    title,MessageBoxButtons.YesNoCancel,MessageBoxIcon.Question,MessageBoxDefaultButton.Button2);
                if(choice==DialogResult.Cancel)return;
                shortcut=choice==DialogResult.Yes;
            }
            string note;
            var backup=RadioUpdate.Apply(path,restore,shortcut,Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory),out note);
            MessageBox.Show((restore?"Restored the original 1.9.2 plugin.":"R4 Preview installed.")+
                "\r\nYour current radio.ini was preserved.\r\n"+note+"\r\n\r\nBackup folder\r\n"+backup,
                title,MessageBoxButtons.OK,MessageBoxIcon.Information);
        } catch(Exception e) {
            MessageBox.Show("Setup could not finish.\r\n\r\n"+e.Message+"\r\n\r\nCheck START HERE.txt for recovery directions.",
                title,MessageBoxButtons.OK,MessageBoxIcon.Warning);
        }
    }
}
