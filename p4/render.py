"""Offline local preview speech generator. Only processes author scripts and bundled Kokoro voices."""
from pathlib import Path
import os,sys,time,json,re,hashlib
os.environ['OMP_NUM_THREADS']='1'; os.environ['OPENBLAS_NUM_THREADS']='1'
import onnxruntime as ort
from kokoro_onnx import Kokoro
import numpy as np
root=Path(sys.argv[1])
studio=Path(__file__).resolve().parent/'new-clips'
pack=studio.parent/'P2-studio.json'
groups=json.loads(pack.read_text('utf-8-sig'))
local=json.loads((studio.parent/'P2-local.json').read_text('utf-8-sig'))
so=ort.SessionOptions()
so.intra_op_num_threads=4;so.inter_op_num_threads=1
so.add_session_config_entry("session.intra_op.allow_spinning","0")
so.log_severity_level=3
session=ort.InferenceSession(str(root/'kokoro-v1.0.int8.onnx'),sess_options=so,providers=['CPUExecutionProvider'])
tts=Kokoro.from_session(session,str(root/'voices-v1.0.bin'))
# Bandlimited midpoint interpolation from 24 to 48 kHz, odd/even polyphase.
t=np.arange(-15.5,16,1.)
fir=np.sinc(t)*np.kaiser(len(t),8);fir/=fir.sum()
def upsample(x):
    x=np.asarray(x,dtype='float64')
    y=np.empty(x.size*2)
    y[::2]=x
    y[1::2]=np.convolve(np.pad(x,(15,16)),fir,mode='valid')
    return y
def normalize(audio):
    assert np.isfinite(audio).all()
    n=240; ramp=np.linspace(0.,1.,n)
    audio[:n]*=ramp;audio[-n:]*=ramp[::-1]
    selected=np.abs(audio)>.02
    assert selected.sum()>2400
    rms=np.sqrt(np.mean(audio[selected]**2));peak=np.max(np.abs(audio))
    audio*=min(.13/rms,.70/peak,2.)
    pcm=np.rint(audio*32767).astype('<i2')
    check=pcm.astype(np.float64)/32768.
    return pcm.tobytes(),float(np.max(np.abs(check))),float(np.sqrt(np.mean(check[selected]**2)))
def render(name,group,text,i,voice,speed):
    path=studio/name/f'{group}-{i:03d}.pcm'
    path.parent.mkdir(exist_ok=True)
    if path.exists() and not '--fresh' in sys.argv: return False
    text=re.sub(r'\[[^]]*\]','',text)
    text=' '.join(text.replace('Leonida','Lee-oh-nee-dah').replace('Gellhorn','Gell-horn').split())
    for attempt in range(4):
        audio,rate=tts.create(text,voice=voice,speed=speed,lang='en-us')
        assert rate==24000
        if len(audio)/rate<11.9:break
        speed*=max(1.04,len(audio)/rate/11.5)
    else:raise ValueError('Over 12 seconds '+str(path))
    pcm,peak,rms=normalize(upsample(audio))
    assert .75<len(pcm)/96000<12
    temp=path.with_suffix('.part')
    temp.write_bytes(pcm)
    temp.replace(path)
    report=dict(path=f'{name}/{path.name}',voice=voice,speed=float(speed),seconds=len(pcm)/96000,peak=peak,rms=rms,sha256=hashlib.sha256(pcm).hexdigest())
    with (studio.parent/'P2-audio.jsonl').open('a') as f:print(json.dumps(report),file=f)
    return True
t0=time.perf_counter();count=0
for name,voice,speed in [('local','af_bella',1.015),('male','am_michael',1.025),('female','af_heart',1.02)]:
    print('start', name,voice, time.ctime(),flush=True)
    for group,lines in ({'local':local} if name=='local' else groups).items():
        if group not in {'general','news','local'}:continue
        for i,text in enumerate(lines,31 if name=="local" else 9):
            if render(name,group,text,i,voice,speed):
                count+=1
                if count%5==0:print(count,name,group,i,round(time.perf_counter()-t0,2),time.ctime(),flush=True)
print('OK',count,round(time.perf_counter()-t0,2),flush=True)
