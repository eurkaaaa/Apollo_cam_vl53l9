import sys
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_blocks_tflite import TfLiteReference
HERE=Path(__file__).resolve().parents[1]; D=HERE/'dumps'
TFLITE=Path(r'D:/STM32/stm32ai-modelzoo/object_detection/ssd_mobilenet_v2_fpnlite/ST_pretrainedmodel_public_dataset/coco_2017_80_classes/ssd_mobilenet_v2_fpnlite_100_256/ssd_mobilenet_v2_fpnlite_100_256_int8.tflite')
CINFO=Path(r'C:/Users/haoli/.stm32cubemx/network_output/network_c_info.json')
ref=TfLiteReference(TFLITE,CINFO)
ref.prepare(['Transpose_564_out_0'])
out=ref.run(np.frombuffer((D/'epoch000_Input_2_out_0.bin').read_bytes(),np.uint8).reshape(ref.input_shape))
board=np.frombuffer((D/'epoch134_Transpose_564_out_0.bin').read_bytes(),np.float32)
print('board[:8]',board[:8].tolist())
print('script ref (idx474 dequant) first8',out['Transpose_564_out_0'].reshape(-1)[:8].tolist())
for idx in (473,474,475):
    a=np.asarray(ref.itp.get_tensor(idx)).reshape(-1)
    print('\nidx',idx,'dtype',a.dtype,'shape',a.shape,'first8',a[:8].tolist())
    if idx==474:
        for zp in (0,-9):
            f=((a.astype(float)-zp)*0.0114423).astype(np.float32)
            hit=(np.frombuffer(f.tobytes(),np.uint8)==np.frombuffer(board.tobytes(),np.uint8)).mean()
            print(' zp=%d bytehit %.2f%% mae %.8g'%(zp,hit*100,np.abs(f.astype(float)-board.astype(float)).mean()))
    else:
        f=a.astype(np.float32)
        hit=(np.frombuffer(f.tobytes(),np.uint8)==np.frombuffer(board.tobytes(),np.uint8)).mean()
        print(' bytehit %.2f%% mae %.8g corr %.5f'%(hit*100,np.abs(f.astype(float)-board.astype(float)).mean(),np.corrcoef(f.astype(float),board.astype(float))[0,1]))
print('\nboard / scale 是否整数:', np.abs(board/0.0114423-np.round(board/0.0114423)).max())
