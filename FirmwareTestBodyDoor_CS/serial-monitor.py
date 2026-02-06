#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Arduino 序列埠監控器
特點：
- 可以看到輸入的字
- 按 Enter 才傳送
- 輸入和輸出分開顯示
"""

import serial
import threading
import sys
import time

# 設定
PORT = 'COM3'
BAUDRATE = 115200

def read_from_arduino(ser):
    """持續讀取 Arduino 的輸出"""
    while True:
        try:
            if ser.in_waiting > 0:
                data = ser.readline().decode('utf-8', errors='ignore').strip()
                if data:
                    print(f"\r[Arduino] {data}")
                    print(">> ", end='', flush=True)  # 重新顯示輸入提示
        except Exception as e:
            print(f"\n讀取錯誤: {e}")
            break
        time.sleep(0.01)

def main():
    print("=" * 60)
    print("Arduino 序列埠監控器")
    print("=" * 60)
    print(f"連接埠: {PORT}")
    print(f"鮑率: {BAUDRATE}")
    print("=" * 60)
    print("使用說明：")
    print("  - 輸入指令後按 Enter 傳送")
    print("  - 按 Ctrl+C 退出")
    print("=" * 60)
    print()

    try:
        # 開啟序列埠
        ser = serial.Serial(PORT, BAUDRATE, timeout=1)
        print(f"✓ 成功連接到 {PORT}\n")

        # 啟動讀取執行緒
        reader_thread = threading.Thread(target=read_from_arduino, args=(ser,), daemon=True)
        reader_thread.start()

        # 主迴圈：處理使用者輸入
        while True:
            try:
                command = input(">> ")
                if command.strip():
                    ser.write((command + '\n').encode('utf-8'))
            except KeyboardInterrupt:
                print("\n\n正在關閉...")
                break
            except EOFError:
                break
            except Exception as e:
                print(f"\n錯誤: {e}")
                break

        ser.close()
        print("已斷開連接")

    except serial.SerialException as e:
        print(f"\n✗ 無法開啟 {PORT}")
        print(f"  錯誤: {e}")
        print("\n請檢查：")
        print("  1. Arduino 是否已連接")
        print("  2. COM 埠是否正確")
        print("  3. 沒有其他程式占用序列埠")
        input("\n按 Enter 鍵退出...")
    except Exception as e:
        print(f"\n未預期的錯誤: {e}")
        input("\n按 Enter 鍵退出...")

if __name__ == "__main__":
    main()