import sys
import os
import shutil

def parse_pchtxt(pchtxt_path):
    nso_bid = None
    offset_shift = 0
    enabled = False
    patches = []

    with open(pchtxt_path, 'r', encoding='utf-8') as f:
        for raw_line in f:
            line = raw_line.split('//')[0].strip()
            if not line:
                continue
            if line.startswith('@nsobid-'):
                nso_bid = line.split('@nsobid-')[1].strip().upper()
            elif line.startswith('@flag offset_shift'):
                parts = line.split()
                if len(parts) >= 3:
                    offset_shift = int(parts[2], 16)
            elif line.lower() == '@enabled':
                enabled = True
            elif line.lower() in ('@disabled', '@stop'):
                enabled = False
            elif enabled and not line.startswith('@'):
                parts = line.split()
                if len(parts) >= 2:
                    offset = int(parts[0], 16) + offset_shift
                    data = bytes.fromhex(parts[1])
                    patches.append((offset, data))

    return nso_bid, patches

def build_ips32(patches, ips_out_path):
    with open(ips_out_path, 'wb') as f:
        f.write(b'IPS32')
        for offset, data in patches:
            f.write(offset.to_bytes(4, byteorder='big'))
            f.write(len(data).to_bytes(2, byteorder='big'))
            f.write(data)
        f.write(b'EEOF')

def apply_ips32_to_binary(ips_path, main_in_path, main_out_path):
    shutil.copy2(main_in_path, main_out_path)
    with open(ips_path, 'rb') as f_ips:
        header = f_ips.read(5)
        if header != b'IPS32':
            raise ValueError("Format file bukan IPS32 yang valid.")

        with open(main_out_path, 'r+b') as f_bin:
            while True:
                offset_bytes = f_ips.read(4)
                if not offset_bytes or offset_bytes == b'EEOF':
                    break
                offset = int.from_bytes(offset_bytes, byteorder='big')
                size = int.from_bytes(f_ips.read(2), byteorder='big')
                patch_data = f_ips.read(size)
                f_bin.seek(offset)
                f_bin.write(patch_data)

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print("Penggunaan:")
        print("  1. Buat IPS saja     : python patch_ffr.py mod.pchtxt")
        print("  2. Buat IPS & Patch  : python patch_ffr.py mod.pchtxt main")
        sys.exit(1)

    pchtxt_file = sys.argv[1]
    bid, patch_list = parse_pchtxt(pchtxt_file)

    if not bid:
        print("Error: Tag @nsobid- tidak ditemukan di dalam file .pchtxt")
        sys.exit(1)

    ips_filename = f"{bid}.ips"
    build_ips32(patch_list, ips_filename)
    print(f"[OK] File IPS32 dibuat: {ips_filename} ({len(patch_list)} entri patch)")

    if len(sys.argv) >= 3:
        main_file = sys.argv[2]
        if os.path.exists(main_file):
            patched_main = f"{main_file}_patched"
            apply_ips32_to_binary(ips_filename, main_file, patched_main)
            print(f"[OK] File binary berhasil ditambal: {patched_main}")
        else:
            print(f"Error: File '{main_file}' tidak ditemukan.")
