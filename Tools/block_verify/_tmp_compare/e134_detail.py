import sys
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_blocks_tflite import TfLiteReference
HERE = Path(__file__).resolve().parents[1]
D = HERE/'dumps'
TFLITE = Path(r'D:/STM32/stm32ai-modelzoo/object_detection/ssd_mobilenet_v2_fpnlite/ST_pretrainedmodel_public_dataset/coco_2017_80_classes/ssd_mobilenet_v2_fpnlite_100_256/ssd_mobilenet_v2_fpnlite_100_256_int8.tflite')
CINFO = Path(r'C:/Users/haoli/.stm32cubemx/network_output/network_c_info.json')
ref = TfLiteReference(TFLITE, CINFO)
names = ['Dequantize_563_out_0','Transpose_564_out_0','Transpose_550_out_0']
ref.prepare(names)
print('map', ref.map, 'unmapped', ref.unmapped)
feed = np.frombuffer((D/'epoch000_Input_2_out_0.bin').read_bytes(), np.uint8).reshape(ref.input_shape)
r = ref.run(feed)
for n in names:
    if n in ref.map:
        a = r[n]
        print(n, 'shape', a.shape, 'dtype', a.dtype, 'first12', a.reshape(-1)[:12].tolist())

board = np.frombuffer((D/'epoch134_Transpose_564_out_0.bin').read_bytes(), np.float32)
src = np.frombuffer((D/'epoch129_Dequantize_563_out_0.bin').read_bytes(), np.float32)
print('board134 size', board.size, 'src129 size', src.size)
print('board[:12]', board[:12].tolist())
print('src  [:12]', src[:12].tolist())
print('board vs src129 identical bytes?', (np.frombuffer(board.tobytes(),np.uint8)==np.frombuffer(src.tobytes(),np.uint8)).mean())

rr = r['Transpose_564_out_0'].reshape(-1)  # [1,6820,4]
cands = {}
cands['asis']=rr
# board 解释为 [1,4,6820] 然后转置为 [1,6820,4]
b4 = board.reshape(4,6820)
cands['board4x6820_T']=b4.T.reshape(-1)
cands['board4x6820_Trev1']=b4[::-1].T.reshape(-1)
cands['board4x6820']=b4.reshape(-1)
# 轮转 4 个 27280 块
for k in range(4):
    cands[f'roll{k}']=np.roll(board, k*6820)
# tflite ref reshape 成 [4,6820] 再展平（等价于 transpose board 的逆）
r4 = rr.reshape(6820,4).T.reshape(-1)
cands['ref_as4x6820']=r4
print('\n=== board134 vs tflite Transpose_564 候选命中 ===')
for label, a in cands.items():
    a = np.asarray(a)
    if a.size != board.size: continue
    hit = np.frombuffer(a.astype(np.float32).tobytes(),np.uint8)==np.frombuffer(board.tobytes(),np.uint8)
    mae = np.abs(a.astype(float)-board.astype(float)).mean()
    print(f'  {label:22s} bytehit={hit.mean()*100:6.2f}% mae={mae:.6g} corr={np.corrcoef(a,board)[0,1]:.5f}')

print('\n=== src129 vs tflite Dequantize_563 ===')
if 'Dequantize_563_out_0' in r:
    rd = r['Dequantize_563_out_0'].reshape(-1)
    print('hit', (np.frombuffer(rd.astype(np.float32).tobytes(),np.uint8)==np.frombuffer(src.tobytes(),np.uint8)).mean(), 'mae', np.abs(rd.astype(float)-src.astype(float)).mean())
