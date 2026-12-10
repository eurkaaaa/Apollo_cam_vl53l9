import sys
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_blocks_tflite import TfLiteReference
HERE=Path(__file__).resolve().parents[1]; D=HERE/'dumps'
ref=TfLiteReference(Path(r'D:/STM32/stm32ai-modelzoo/object_detection/ssd_mobilenet_v2_fpnlite/ST_pretrainedmodel_public_dataset/coco_2017_80_classes/ssd_mobilenet_v2_fpnlite_100_256/ssd_mobilenet_v2_fpnlite_100_256_int8.tflite'),Path(r'C:/Users/haoli/.stm32cubemx/network_output/network_c_info.json'))
ref.prepare(['Transpose_550_out_0'])
ref.run(np.frombuffer((D/'epoch000_Input_2_out_0.bin').read_bytes(),np.uint8).reshape(ref.input_shape))
board=np.frombuffer((D/'epoch135_Transpose_550_out_0.bin').read_bytes(),np.float32)
r=np.asarray(ref.itp.get_tensor(467)).astype(np.float32)
print('shape board/ref',board.shape,r.shape)
bu=np.frombuffer(board.tobytes(),np.uint8); ru=np.frombuffer(r.tobytes(),np.uint8)
neq=np.where(bu!=ru)[0]
print('byte diff count',neq.size,'of',bu.size,'(%.4f%%)'%(100*neq.size/bu.size))
d=board-r
nzi=np.where(d!=0)[0]
print('float elem diff',nzi.size,'max |d| finite',np.nanmax(np.abs(d[np.isfinite(d)])))
print('board nan/inf',int((~np.isfinite(board)).sum()),'ref nan/inf',int((~np.isfinite(r)).sum()))
print('board finite min/max',float(board[np.isfinite(board)].min()),float(board[np.isfinite(board)].max()))
print('diff elem hist: |d|<1e-6',int((np.abs(d)<1e-6).sum()),'|d|<0.01',int((np.abs(d)<0.01).sum()),'|d|>=1',int((np.abs(d)>=1).sum()))
print('first 10 diff indices',nzi[:10].tolist())
print('first 10 diff values board',board[nzi[:10]].tolist(),'ref',r[nzi[:10]].tolist())
print('byte diff positions grouped by float elem (first 20)',np.unique(neq//4)[:20].tolist())
