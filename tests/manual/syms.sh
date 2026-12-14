# !/bin/sh
# A firmware (ELF) globalis valtozoinak cimet Renode-valtozokent irja ki:
# $rr_count = 0x20000c50 (tomboknel meg: $rr_count_1, $rr_count_2 ... = a kovetkezo 32 bites szavak)
# Igy a Renode konzolon a valtozo nevevel lehet olvasni:  sysbus ReadDoubleWord $rr_count
# A "tasks" tombbol a TCB mezok is: $tcb<i>_status, $tcb<i>_prio, $tcb<i>_baseprio (TCB merete 24 bajt)
NM="${NM:-arm-none-eabi-nm}"
"$NM" -S --size-sort "$1" | awk '
  $3 ~ /^[BbDd]$/ {
    name=$4; addr=strtonum("0x"$1); size=strtonum("0x"$2);
    if (name ~ /^[A-Za-z_][A-Za-z0-9_]*$/) {
      printf("$%s = 0x%x\n", name, addr);
      n = size/4; if (n > 16) n = 16;
      for (i = 1; i < n; i++) printf("$%s_%d = 0x%x\n", name, i, addr + 4*i);
      if (name == "tasks") for (i = 0; i < 4; i++) {
        printf("$tcb%d_status = 0x%x\n", i, addr + 24*i + 8);
        printf("$tcb%d_prio = 0x%x\n", i, addr + 24*i + 21);
        printf("$tcb%d_baseprio = 0x%x\n", i, addr + 24*i + 22);
      }
    }
  }'
