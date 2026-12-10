import sys
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_blocks_tflite import TfLiteReference
HERE=Path(__file__).resolve().parents[1]; D=HERE/'dumps'
ref=TfLiteReference(Path(r'D:/STM32/stm32ai-modelzoo/object_detection/ssd_mobilenet_v2_fpnlite/ST_pretrainedmodel_public_dataset/coco_2017_80_classes/ssd_mobilenet_v2_fpnlite_100_256/ssd_mobilenet_v2_fpnlite_100_256_int8.tflite'),Path(r'C:/Users/haoli/.stm32cubemx/network_output/network_c_info.json'))
names=['Conv2D_57_off_bias_out_106','Add_72_out_0']
ref.prepare(names)
feed=np.frombuffer((D/'epoch000_Input_2_out_0.bin').read_bytes(),np.uint8).reshape(ref.input_shape)
rr=ref.run(feed)
for n,f in [('Conv2D_57_off_bias_out_106','epoch017_in_Conv2D_57_off_bias_out_106.bin'),('Add_72_out_0','epoch017_Add_72_out_0.bin')]:
    b=np.frombuffer((D/f).read_bytes(),np.int8).astype(int)
    r=rr[n].transpose(0,3,1,2).reshape(1,2,16,32,32).transpose(0,1,3,4,2).reshape(-1).astype(int)
    d=b-r
    print('===',n)
    print('board uniq',np.unique(b).size,'ref uniq',np.unique(r).size,'zero frac',float((b==0).mean()),float((r==0).mean()))
    print('board mean/std',round(float(b.mean()),2),round(float(b.std()),2),'ref',round(float(r.mean()),2),round(float(r.std()),2))
    print('hit',float((d==0).mean()),'MAE',round(float(np.abs(d).mean()),2),'max',int(np.abs(d).max()))
    print('hist d[-5..5]',{k:int((d==k).sum()) for k in range(-5,6)})
    # 仿射
    A=np.vstack([r,np.ones(len(r))]).T
    a,bb=np.linalg.lstsq(A,b,rcond=None)[0]
    print('affine a,b',round(float(a),4),round(float(bb),3))
    # 前 32 字节
    print('board[:32]',b[:32].tolist())
    print('ref  [:32]',r[:32].tolist())
