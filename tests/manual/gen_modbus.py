# A t8_modbus.resc legeneralasa: a Modbus RTU keresek bajtjait (CRC-vel) a Renode USART3-ra irja be,
# bajtonkent ~100 us kozzel (1 karakter 115200 baudnal ~87 us). A valaszt a UART TX fajl-backendje menti.
import sys

def crc16(d):
    c = 0xFFFF
    for b in d:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c

def frame(*bytes_):
    d = list(bytes_)
    c = crc16(d)
    return d + [c & 0xFF, c >> 8]

def hx(b): return " ".join("%02X" % x for x in b)

_T = str.maketrans('áéíóöőúüűÁÉÍÓÖŐÚÜŰ','aeiooouuuAEIOOOUUU')
out = []
w = lambda line: out.append(line.translate(_T))   # a Renode konzol nem kezeli az ekezeteket
w('# T8 - Modbus RTU slave a RTOS-en (app_modbus), kezi Renode-teszt.')
w('# A "mestert" mi jatsszuk: a kereseket bajtonkent a USART3 bemenetere irjuk (sysbus.usart3 WriteChar),')
w('# a firmware valaszat a UART kimenetebol mentjuk fajlba (CreateFileBackend), a vegen kiirjuk hexben.')
w('# FIGYELEM: ezt a fajlt a tests/manual/gen_modbus.py generalja (a CRC-ket is az szamolja).')
w('mach create "t8"')
w('machine LoadPlatformDescription @renode/stm32f756.repl')
w('sysbus LoadELF @build/modbus/rtos_sim.elf')
w('sysbus.usart3 CreateFileBackend @C:/stm32f7_rtos/NOTES/manual_test/_tx.bin')
w('emulation RunFor "0.005"')
w('echo "=== firmware elindult (5 ms), a slave a 01-es cimen var ==="')

def send(title, req, expect):
    w('echo ""')
    w('echo "--- %s ---"' % title)
    w('echo "kérés   : %s"' % hx(req))
    w('echo "elvárt válasz: %s"' % expect)
    for b in req:
        w('sysbus.usart3 WriteChar 0x%02X' % b)
        w('emulation RunFor "0.0001"')
    w('emulation RunFor "0.015"')

def counters():
    w('echo "számlálók: frames_ok, crc_errors, frames_ignored, exceptions_sent, responses_sent"')
    for s in ("frames_ok", "crc_errors", "frames_ignored", "exceptions_sent", "responses_sent"):
        w('sysbus ReadDoubleWord $%s' % s)

r = frame(1, 3, 0, 2, 0, 2)
send("M1: Read Holding Registers, reg 2..3", r, hx(frame(1, 3, 4, 0x12, 0x34, 0xAB, 0xCD))); counters()
r = frame(1, 6, 0, 5, 0x5A, 0x5A)
send("M2a: Write Single Register, reg5 = 0x5A5A (a válasz a kérés visszhangja)", r, hx(r)); counters()
r = frame(1, 3, 0, 5, 0, 1)
send("M2b: visszaolvasás reg5", r, hx(frame(1, 3, 2, 0x5A, 0x5A))); counters()
r = frame(1, 3, 0, 2, 0, 1); r[-1] ^= 0xFF
send("M3: hibás CRC -> néma eldobás, nincs válasz", r, "(nincs)"); counters()
r = frame(7, 3, 0, 2, 0, 1)
send("M4: másik slave címe (7) -> figyelmen kívül hagyja", r, "(nincs)"); counters()
r = frame(1, 0x2B, 0, 0, 0, 0)
send("M5: ismeretlen funkciókód (0x2B) -> 1-es kivétel", r, hx(frame(1, 0xAB, 1))); counters()
r = frame(1, 3, 0, 6, 0, 4)
send("M6: tartományon kívüli cím (reg 6..9) -> 2-es kivétel", r, hx(frame(1, 0x83, 2))); counters()
r = frame(1, 3, 0, 0, 0, 0)
send("M7: 0 regiszter kérése -> 3-as kivétel", r, hx(frame(1, 0x83, 3))); counters()
r = frame(1, 3, 0, 0, 0, 1)
send("M8a: reg0 (szenzor) olvasása; a szenzor-task 100 ms-onként növeli", r, "01 03 02 00 xx CRC (xx ~ C9)")
w('echo ""')
w('echo "--- 310 ms várakozás, közben a többi task fut ---"')
w('emulation RunFor "0.31"')
send("M8b: reg0 újraolvasása (3-4 mintával nagyobb kell)", r, "01 03 02 00 yy CRC (yy = xx + 3 vagy 4)")
w('echo ""')
w('echo "=== M9: 20 egymas utani keres (M1), keresenkent 30 ms ==="')
r = frame(1, 3, 0, 2, 0, 2)
for k in range(20):
    for b in r:
        w('sysbus.usart3 WriteChar 0x%02X' % b)
        w('emulation RunFor "0.0001"')
    w('emulation RunFor "0.03"')
w('echo "M9 utan: responses_sent (8 + 20 = 28 kell), rx_overflow (0 kell):"')
w('sysbus ReadDoubleWord $responses_sent')
w('sysbus ReadDoubleWord $rx_overflow')
w('echo ""')
w('echo "=== M10: a tobbi task is el (kb. 1 s utan): sensor_count, heartbeat_counter ==="')
w('sysbus ReadDoubleWord $sensor_count')
w('sysbus ReadDoubleWord $heartbeat_counter')
open(sys.argv[1] if len(sys.argv) > 1 else "tests/manual/t8_modbus.resc", "w", newline="\n").write("\n".join(out) + "\n")
