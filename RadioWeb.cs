using System;
using System.IO;
using System.Diagnostics;
using System.Windows.Forms;
using System.Globalization;
using System.Text;

// Only opens Google's site. No extension, remote debugging or account access.
internal static class RadioWeb {
 [STAThread]
 static void Main() {
  try {
   string root=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"RadioWeb");
   string browser=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFiles),"Google","Chrome","Application","chrome.exe");
   string profile=Path.Combine(root,"MusicProfile");
   string marker=Path.Combine(root,"window.txt");
   Directory.CreateDirectory(profile);
   var start=new ProcessStartInfo(browser,"--user-data-dir=\""+profile+"\" --app=https://music.youtube.com/ --no-first-run --no-default-browser-check");
   start.UseShellExecute=false;
   using (var p=Process.Start(start)) {
    if (p.WaitForExit(1250)) return; // Chrome forwarded it to the existing music window
    long created=p.StartTime.ToUniversalTime().ToFileTimeUtc();
    File.WriteAllText(marker,p.Id.ToString(CultureInfo.InvariantCulture)+" "+created.ToString(CultureInfo.InvariantCulture)+"\n",Encoding.ASCII);
   }
  } catch(Exception e) {MessageBox.Show(e.Message,"YouTube Music - Radio");}
 }
}