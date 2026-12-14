# !/bin/sh
# Egy kezi Renode-teszt futtatasa; a konzol teljes kimenete a NOTES/manual_test/<teszt>.log fajlba kerul.
# Hasznalat (a projekt gyokeribol):  sh tests/manual/run.sh t1_rr        (vagy: sh tests/manual/run.sh all)
export NM="${NM:-C:/Program Files (x86)/Arm/GNU Toolchain mingw-w64-i686-arm-none-eabi/bin/arm-none-eabi-nm.exe}"
export PATH="/c/Program Files/Renode:$PATH"
OUT=NOTES/manual_test; mkdir -p "$OUT"
run() {
    t="$1"
    elf=$(grep -o 'build/[a-z_]*/rtos_sim.elf' "tests/manual/$t.resc" | head -1)
    sh tests/manual/syms.sh "$elf" > "$OUT/_syms_$t.resc"
    {
        echo "##### $t  ($(date '+%Y-%m-%d %H:%M'))  firmware: $elf"
        echo "##### Renode parancsok: include syms; include tests/manual/$t.resc"
        renode --disable-xwt --console -e "include @$OUT/_syms_$t.resc; include @tests/manual/$t.resc; quit" 2>&1
    } | sed 's/\x1b\[[0-9;]*m//g' | tr -d '\r' > "$OUT/$t.log"
    rm -f "$OUT/_syms_$t.resc"
    if [ -f "$OUT/_tx.bin" ]; then
        { echo ""; echo "##### A firmware altal a UART-on kikuldott bajtok sorban (hex):"; od -An -v -tx1 "$OUT/_tx.bin"; } >> "$OUT/$t.log"
        rm -f "$OUT/_tx.bin"
    fi
    echo "== $t kesz -> $OUT/$t.log"
}
if [ "$1" = all ]; then
    for f in tests/manual/t*.resc; do run "$(basename "$f" .resc)"; done
else
    run "$1"
fi
