// Vice Air phone test. Uses Windows' built-in delta API. No network access.
using System;
using System.IO;
using System.Security.Cryptography;
using System.Runtime.InteropServices;
using System.Windows.Forms;
public static class PhoneSetup {
    const string Old="BF4C5A5EDE35B82BD2A618368ABDD103F394E369DFA31599EDB7A16B64D276DE";
    const string New="6AF94FC812467407581BC9C2C9B7A86BC0CCB62356F86FACEEDC6BD4E2AFBBDF", Icon="0EB08BFCC4219B44822C65BA7BC500AA47FAF6C5D43AEBE971760DE3AF2291E4", Patch="15815A559206DC28C0A6A8893178D5ECA04443CF61C2B986927FA1CB8EC98870";
    const string Caption="Vice Air Radio | Phone preview 4";
    [DllImport("msdelta.dll",CharSet=CharSet.Unicode,ExactSpelling=true,SetLastError=true)]
    [DefaultDllImportSearchPaths(DllImportSearchPath.System32)]
    static extern bool ApplyDeltaW(long flags,string source,string patch,string output);
    static string Hash(string f) {
        using(var h=SHA256.Create())using(var stream=File.OpenRead(f))
            return BitConverter.ToString(h.ComputeHash(stream)).Replace("-","");
    }
    static void Check(bool ok,string msg) {if(!ok)throw new InvalidOperationException(msg);}
    static void Plain(string path) {
        var attrs=File.GetAttributes(path);
        Check((attrs&FileAttributes.ReparsePoint)==0,"Use the real installation folders. Linked paths are unsupported.");
    }
    public static void Run(string file,string pack,bool restore) {
        file=Path.GetFullPath(file);
        var plugins=Path.GetDirectoryName(file);
        var root=Path.GetDirectoryName(plugins);
        Check(Path.GetFileName(file).Equals("gta6-custom-radio.asi",StringComparison.OrdinalIgnoreCase) &&
              Path.GetFileName(plugins).Equals("plugins",StringComparison.OrdinalIgnoreCase),"Select plugins\\gta6-custom-radio.asi");
        Plain(root); Plain(plugins); Plain(file);
        var scripts=Path.Combine(root,"scripts");
        var tile=Path.Combine(scripts,"vice-air");
        var icon=Path.Combine(tile,"vice-air.png");
        var original=file+".r4-before-phone.bak";
        Check(Hash(file)==(restore?New:Old),"This installer requires the exact public R4 build. Restore any other preview first.");
        if(Directory.Exists(scripts))Plain(scripts);
        if(Directory.Exists(tile))Plain(tile);
        var temp=Path.Combine(plugins,"vice-air-"+Guid.NewGuid().ToString("N")+".tmp");
        bool added=false;
        try {
            if(restore) {
                Plain(original);
                Check(Hash(original)==Old,"The saved R4 plugin did not match. No changes made.");
                File.Copy(original,temp);
                Check(Hash(temp)==Old && Hash(file)==New,"The installation changed. Close the game and retry.");
                File.Replace(temp,file,null);
                if(File.Exists(icon) && Hash(icon)==Icon) File.Delete(icon);
                return;
            }
            var patch=Path.Combine(pack,"Phone.delta");
            var art=Path.Combine(pack,"vice-air.png");
            Check(Hash(patch)==Patch && Hash(art)==Icon,"The preview files did not match. Extract the complete ZIP.");
            Check(!File.Exists(icon),"A phone icon already exists. Keep a copy and move it aside first.");
            if(File.Exists(original)) {Plain(original);Check(Hash(original)==Old,"An existing backup differs. It was left untouched.");}
            Check(ApplyDeltaW(0,file,patch,temp) && Hash(temp)==New,"Could not reproduce the public phone build.");
            if(!File.Exists(original))File.Copy(file,original);
            Check(Hash(original)==Old && Hash(file)==Old,"Backup verification failed.");
            Directory.CreateDirectory(tile); Plain(scripts); Plain(tile);
            File.Copy(art,icon); added=true;
            Check(Hash(icon)==Icon,"Icon verification failed.");
            File.Replace(temp,file,null);added=false;
        } finally {
            if(added && File.Exists(icon) && Hash(icon)==Icon)File.Delete(icon);
            if(File.Exists(temp))File.Delete(temp);
        }
    }
    [STAThread] public static void Main(){
        try {
            using(var dlg=new OpenFileDialog{Title="Select the installed public R4 radio plugin",Filter="Vice Air Radio|gta6-custom-radio.asi",CheckFileExists=true}) {
                if(dlg.ShowDialog()!=DialogResult.OK)return;
                bool restore=Hash(dlg.FileName)==New;
                string ask=restore?"Restore the original R4 plugin and remove the matching phone icon?":"Install the optional Phone P4 preview over public R4? A verified backup will stay beside the plugin.";
                if(MessageBox.Show(ask+"\n\nClose the game and runner before continuing.\n"+dlg.FileName,Caption,MessageBoxButtons.OKCancel,MessageBoxIcon.Information,MessageBoxDefaultButton.Button2)!=DialogResult.OK)return;
                Run(dlg.FileName,AppDomain.CurrentDomain.BaseDirectory,restore);
                MessageBox.Show(restore?"Restored R4. Your radio settings were preserved.":"Phone preview installed. Open Vice Air on the in-game phone.",Caption);
            }
        } catch(Exception ex) {MessageBox.Show(ex.Message,Caption,MessageBoxButtons.OK,MessageBoxIcon.Warning);}
    }
}
