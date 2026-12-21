$ErrorActionPreference='Stop'
$p2=$PSScriptRoot
$audio=Get-Content "$p2\P2-audio.jsonl" |ForEach-Object { ConvertFrom-Json $_ }
$files=@(31..60|ForEach-Object {"local/local-{0:000}.pcm" -f $_})
foreach($group in "male","female"){$files+=@(9..16|ForEach-Object {"$group/news-{0:000}.pcm" -f $_})}
if($audio.Count -ne 46 -or $files.Count -ne 46){throw 'bad clip count'}
$all=[IO.MemoryStream]::new()
$out=[IO.BinaryWriter]::new($all)
$out.Write([uint32]0x324E4156)
$offset=192
foreach($file in $files){
 $data=$audio|Where-Object path -eq $file
 $p="$p2\new-clips\$file"
 if(!$data -or $data.peak -gt 0.71 -or $data.seconds -le 0.75 -or $data.seconds -ge 12 -or $data.rms -lt 0.02 -or (Get-FileHash $p).Hash -ne $data.sha256){throw "bad recording $file"}
 $out.Write([uint32]$offset)
 $offset+=(Get-Item $p).Length
}
$out.Write([uint32]$offset)
foreach($file in $files){$out.Write([io.file]::ReadAllBytes("$p2\new-clips\$file"))}
if($all.Length -ne $offset){throw 'wrong bank length'}
[io.file]::WriteAllBytes("$p2\ViceAirNews.bank",$all.ToArray())
$out.Dispose();$all.Dispose()
"Verified 46 audio files"
$audio|Measure-Object seconds -Sum -Maximum|Select-Object Sum,Maximum
Get-FileHash "$p2\ViceAirNews.bank"|ForEach-Object Hash
