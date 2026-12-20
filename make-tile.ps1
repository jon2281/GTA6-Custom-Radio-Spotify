# Vice Air UI asset. Rebuild at 256 px with Windows PowerShell / PowerShell 7.
Add-Type -AssemblyName System.Drawing
$asset = Join-Path $PSScriptRoot 'vice-air.png'
$bmp = [Drawing.Bitmap]::new(256,256,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
$g = [Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = [Drawing.Drawing2D.SmoothingMode]::AntiAlias
function Ink($c) { [Drawing.ColorTranslator]::FromHtml("#$c") }
function Solid($c){ [Drawing.SolidBrush]::new((Ink $c)) }
function Gradient($x,$y,$w,$h,$a,$b,$deg){[Drawing.Drawing2D.LinearGradientBrush]::new([Drawing.Rectangle]::new($x,$y,$w,$h),(Ink $a),(Ink $b),[single]$deg)}
function Circle($b,$x,$y,$r){ $g.FillEllipse($b,[single]($x-$r),[single]($y-$r),[single]($r*2),[single]($r*2)) }
function ArcLine($c,$width,$r,$start,$length){
 $p=[Drawing.Pen]::new((Ink $c),[single]$width); $p.StartCap='Round';$p.EndCap='Round'
 $g.DrawArc($p,[single](128-$r),[single](128-$r),[single](2*$r),[single](2*$r),[single]$start,[single]$length);$p.Dispose()
}
$path=[Drawing.Drawing2D.GraphicsPath]::new()
$path.AddArc(0,0,106,106,180,90);$path.AddArc(150,0,106,106,270,90);$path.AddArc(150,150,106,106,0,90);$path.AddArc(0,150,106,106,90,90);$path.CloseFigure()
$g.FillPath((Gradient 0 0 256 256 '123C50' '100F2A' 60),$path)
$g.DrawPath([Drawing.Pen]::new((Ink '295065'),2),$path)
Circle (Gradient 27 27 202 202 '28F4D1' 'ED4188' 40) 128 128 101
Circle (Solid '080E22') 128 128 95
foreach($r in 72,81,90){ ArcLine '193849' 2 $r 0 360 }
ArcLine '50F8DC' 6 82 195 52; ArcLine '1FADA7' 3 73 198 31
ArcLine 'FF4E8A' 6 82 15 52; ArcLine 'BA477F' 3 73 18 31
Circle (Gradient 65 65 126 126 'FFBD5B' 'FF278A' 90) 128 128 62
foreach($y in 131,144,157,170,183){$g.FillRectangle((Solid '080E22'),65,$y,126,([int](($y-131)/13)+3))}
$line=[Drawing.Drawing2D.GraphicsPath]::new()
$line.AddPolygon([Drawing.Point[]]@([Drawing.Point]::new(94,98),[Drawing.Point]::new(113,98),[Drawing.Point]::new(126,132),[Drawing.Point]::new(155,85),[Drawing.Point]::new(177,85),[Drawing.Point]::new(131,157),[Drawing.Point]::new(116,157)))
$g.DrawPath([Drawing.Pen]::new((Ink '100F2A'),7),$line)
$g.FillPath((Solid 'F3FFFC'),$line)
$g.Dispose();$bmp.Save($asset,[Drawing.Imaging.ImageFormat]::Png);$bmp.Dispose()
