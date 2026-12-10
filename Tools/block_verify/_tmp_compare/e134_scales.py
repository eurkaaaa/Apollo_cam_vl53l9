import sys
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_blocks_tflite import TfLiteReference, qfreq
HERE=Path(__file__).resolve().parents[1]; D=HERE/'dumps'
TFLITE=Path(r'D:/STM32/stm32ai-modelzoo/object_detection/ssd_mobilenet_v2_fpnlite/ST_pretrainedmodel_public_dataset/coco_2017_80_classes/ssd_mobilenet_v2_fpnlite_100_256/ssd_mobilenet_v2_fpnlite_100_256_int8.tflite')
CINFO=Path(r'C:/Users/haoli/.stm32cubemx/network_output/network_c_info.json')
ref=TfLiteReference(TFLITE,CINFO)
ref.prepare(['Transpose_564_out_0','Transpose_550_out_0'])
print('=== tflite idx 470..476 ===')
for d in ref.details:
    if 470<=d['index']<=476:
        s,z=qfreq(d)
        print(d['index'], d['name'][:80], d['shape'], d['dtype'], 'scale',s,'zp',z)
board=np.frombuffer((D/'epoch134_Transpose_564_out_0.bin').read_bytes(),np.float32)
rr=ref.run(np.frombuffer((D/'epoch000_Input_2_out_0.bin').read_bytes(),np.uint8).reshape(ref.input_shape))['Transpose_564_out_0'].reshape(-1)
d=(board.astype(float)-rr.astype(float))
print('\n=== E134 board - ref ===')
print('min/max diff', d.min(), d.max())
step=0.0114423027
ratio=d/step
print('diff/step 最近整数偏差 max', np.abs(ratio-np.round(ratio)).max())
print('diff/step 整数分布', {int(k):int(v) for k,v in zip(*np.unique(np.round(ratio).astype(int),return_counts=True))})
print('diff 非整数倍比例', float((np.abs(ratio-np.round(ratio))>1e-3).mean()))
A=np.vstack([rr.astype(float),np.ones(len(rr))]).T
a,b=np.linalg.lstsq(A,board.astype(float),rcond=None)[0]
print('regression board=a*ref+b : a=%.8f b=%.8f'%(a,b))
print('ref scale candidates: 1/a=%.8f'%(1/a))
print('\n=== E134 board vs src129 各种整形 ===')
src=np.frombuffer((D/'epoch129_Dequantize_563_out_0.bin').read_bytes(),np.float32)
for lab,arr in [('src asis',src),('src[4,6820].T',src.reshape(4,6820).T.reshape(-1)),('src[6820,4].T',src.reshape(6820,4).T.reshape(-1))]:
    dd=board.astype(float)-arr.astype(float)
    print(f'  {lab:20s} hit={(arr==board).mean()*100:6.2f}% mae={np.abs(dd).mean():.6g} corr={np.corrcoef(arr,board)[0,1]:.5f}')
print('\n=== c_info 中相关 scale ===')
import json
c=json.load(open(CINFO,encoding='utf-8'))
for b in c['buffers']:
    if b['name'] in ('Transpose_564_out_0','Dequantize_563_out_0','Transpose_550_out_0'):
        print(b['name'],'scale',b.get('scale'),'zp',b.get('zero_point'),'shape',b.get('shape'),'epochs',b.get('epochs'))
