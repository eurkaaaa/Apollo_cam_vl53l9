#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
PC 模拟 Crazyflie，通过 USB-TTL 向 N6 的 UART7(PA3) 发 CPX 帧。
用途：验证 N6 侧 DMA + IDLE 中断 + RX 回调链路，以及 CTS/控制位识别。

硬件连接：
  USB-TTL TX  -> N6 PA3 (UART7_RX)
  USB-TTL RX  -> N6 PB4 (UART7_TX)   [可选，用于观察 N6 回发的 FF 00]
  GND         -> N6 GND             [必须共地]

依赖：pip install pyserial
用法：
  python pc_uart_probe.py --port COM3                # 单发一个 FF
  python pc_uart_probe.py --port COM3 --bytes FF 00  # 发握手 FF 00
  python pc_uart_probe.py --port COM3 --bytes FF 03 4C 05 00 B5  # disarm 包(不起飞)
  python pc_uart_probe.py --port COM3 --loop         # 周期性重复，便于 SWV 观察
"""
import argparse
import sys
import time

try:
    import serial
except ImportError:
    sys.exit("缺少 pyserial，请先运行: pip install pyserial")


def main():
    ap = argparse.ArgumentParser(description="PC 模拟 CF 向 N6 发 CPX 帧")
    ap.add_argument("--port", required=True, help="串口号，如 COM3 或 /dev/ttyUSB0")
    ap.add_argument("--baud", type=int, default=115200, help="波特率（需与 N6 UART7 一致，当前 115200）")
    ap.add_argument("--bytes", nargs="+", default=["FF"],
                    help="要发送的十六进制字节，空格分隔，不带 0x，如: FF 00")
    ap.add_argument("--loop", action="store_true", help="周期循环发送，直到 Ctrl+C")
    ap.add_argument("--interval", type=float, default=0.5, help="循环发送间隔秒（默认 0.5）")
    ap.add_argument("--gap", type=float, default=0.002, help="同一帧内字节间隔秒（默认 0.002>1ms）")
    ap.add_argument("--rx", action="store_true", help="同时读取 N6 回发的数据并打印")
    args = ap.parse_args()

    try:
        payload = bytes(int(b, 16) for b in args.bytes)
    except ValueError as e:
        sys.exit("字节格式错误（应为不带 0x 的十六进制，如 FF 03）: %s" % e)

    print("端口=%s 波特率=%d 字节=%s (%d 字节)" %
          (args.port, args.baud, " ".join("%02X" % b for b in payload), len(payload)))

    with serial.Serial(args.port, args.baud, bytesize=8, parity="N",
                       stopbits=1, timeout=0.2) as ser:
        try:
            n = 0
            while True:
                ser.write(payload)
                n += 1
                print("[%d] 发送 %s" % (n, " ".join("%02X" % b for b in payload)))
                if args.rx:
                    time.sleep(0.02)
                    got = ser.read(64)
                    if got:
                        print("     收到: " + " ".join("%02X" % b for b in got))
                if not args.loop:
                    break
                time.sleep(args.interval)
        except KeyboardInterrupt:
            print("\n停止")


if __name__ == "__main__":
    main()
