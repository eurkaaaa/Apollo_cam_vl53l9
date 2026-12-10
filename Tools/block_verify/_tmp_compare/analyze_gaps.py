import sys, json
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_blocks_tflite import TfLiteReference

HERE = Path(__file__).resolve().parents[1]
DUMPS = HERE / 'dumps'
TFLITE = Path(r'D:/STM32/stm32ai-modelzoo/object_detection/ssd_mobilenet_v2_fpnlite/ST_pretrainedmodel_public_dataset/coco_2017_80_classes/ssd_mobilenet_v2_fpnlite_100_256/ssd_mobilenet_v2_fpnlite_100_256_int8.tflite')
CINFO = Path(r'C:/Users/haoli/.stm32cubemx/network_output/network_c_info.json')

names = ['Conv2D_14_zero_off_out_10','Conv2D_18_zero_off_out_19','Conv2D_18_off_bias_out_25',
         'Conv2D_26_zero_off_out_37','Conv2D_30_zero_off_out_46','Conv2D_30_off_bias_out_52',
         'Add_45_out_0','Conv2D_57_off_bias_out_106','Add_72_out_0']
ref = TfLiteReference(TFLITE, CINFO)
ref.prepare(names)
raw = (DUMPS/'epoch000_Input_2_out_0.bin').read_bytes()
feed = np.frombuffer(raw, np.uint8).reshape(ref.input_shape)
r = ref.run(feed)

print('=== E4/E5/E6/E7/E8/E11 差异分布（板端 - tflite，按展平 NHWC 顺序） ===')
for n, ep, role in [('Conv2D_14_zero_off_out_10',4,'in'),('Conv2D_18_zero_off_out_19',5,'in'),
                    ('Conv2D_18_off_bias_out_25',6,'in'),('Conv2D_26_zero_off_out_37',7,'in'),
                    ('Conv2D_30_zero_off_out_46',8,'in'),('Conv2D_30_off_bias_out_52',11,'in'),
                    ('Add_45_out_0',11,'out')]:
    fn = f'epoch{ep:03d}_{"in_" if role=="in" else ""}{n}.bin'
    board = np.frombuffer((DUMPS/fn).read_bytes(), np.int8 if r[n].dtype==np.int8 else np.uint8).astype(int)
    rr = r[n].astype(int).reshape(-1)
    d = board - rr
    nz = d != 0
    hist = {k:int((d==k).sum()) for k in range(-3,4)}
    print(f'{n:34s} nonzero={nz.sum()/d.size*100:5.2f}% max|d|={np.abs(d).max():3d} hist[-3..3]={hist}')
    # 空间分布：按 H,W 求差异密度
    if rr.size % (128*128) == 0:
        h = board.size//(128*128)
        dd = d.reshape(h,128,128)
        border = np.zeros_like(dd, bool)
        border[:, :1, :] = border[:, -1:, :] = True
        border[:, :, :1] = border[:, :, -1:] = True
        print(f'   border diff rate={nz.reshape(h,128,128)[border].mean()*100:.2f}% inner={nz.reshape(h,128,128)[~border].mean()*100:.2f}%')

print()
print('=== E17 布局穷举（板端 dump vs tflite idx280 / idx284） ===')
for n, ep, role in [('Conv2D_57_off_bias_out_106',17,'in'),('Add_72_out_0',17,'out')]:
    fn = f'epoch{ep:03d}_{"in_" if role=="in" else ""}{n}.bin'
    board = np.frombuffer((DUMPS/fn).read_bytes(), np.int8).view(np.uint8)
    rr = r[n]  # NHWC [1,32,32,32]
    N,H,W,C = rr.shape
    B = 16
    nchw = rr.transpose(0,3,1,2)  # [1,C,H,W]
    cands = {}
    cands['asis_NHWC_flat'] = rr.reshape(-1)
    cands['NCHW_flat'] = nchw.reshape(-1)
    cands['C16_NCHW_blockCmajor'] = nchw.reshape(1,C//B,B,H,W).reshape(-1)
    cands['C16_NCHW_blockHWinside'] = nchw.reshape(1,C//B,B,H,W).transpose(0,1,3,4,2).reshape(-1)
    cands['C16_NHWC_blockCmajor'] = rr.reshape(1,H,W,C//B,B).reshape(-1)
    cands['C16_NHWC_blockHWinside'] = rr.reshape(1,H,W,C//B,B).transpose(0,1,2,4,3).reshape(-1)
    # 反向通道序
    cands['C16_NHWC_revC'] = rr[..., ::-1].reshape(-1)
    cands['NCHW_revC'] = nchw[:, ::-1].reshape(-1)
    print(f'-- {n} board size={board.size}')
    for label, arr in sorted(cands.items(), key=lambda kv: int((np.ascontiguousarray(kv[1]).view(np.uint8)!=board).sum())):
        a = np.ascontiguousarray(arr).view(np.uint8)
        diff = int((a != board).sum())
        print(f'   {label:26s} diff={diff:6d} ({100*(1-diff/board.size):5.2f}% hit)')
