import numpy as np,json,sys,onnxruntime as ort,re
from kokoro_onnx.tokenizer import Tokenizer
tk=Tokenizer();S=ort.InferenceSession('tts/model.onnx');SR=48000
V={v:np.fromfile(f'tts/{v}.bin','<f4').reshape(-1,1,256) for v in('bm_george',)}
def say(x,v,sp):
  p=tk.phonemize(x,'en-gb');ids=tk.tokenize(p);a=S.run(None,{'input_ids':np.array([[0,*ids,0]]),'style':V[v][len(ids)].astype('f4'),'speed':np.array([sp],'f4')})[0].ravel()
  e=np.convolve(np.abs(a),np.ones(240)/240,'same');w=np.where(e>.006)[0];a=a[max(0,w[0]-500):w[-1]+2200];a[-800:]*=np.linspace(1,0,800);a[:200]*=np.linspace(0,1,200)
  F=np.fft.rfft(a);n=len(a);b=np.fft.irfft(np.concatenate([F,np.zeros(n+1-len(F))]),2*n)*2;return b,p
