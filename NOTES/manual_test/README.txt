KEZI RENODE-TESZTEK
Futtatas a projekt gyokerebol (Git Bash), az arm-none-eabi-nm eleresevel:
  sh tests/manual/run.sh t1_rr        egy teszt
  sh tests/manual/run.sh all          mind
A konzol teljes kimenete ide kerul: NOTES/manual_test/<teszt>.log
Elotte a firmware-eket le kell forditani:  sh tests/build_test_apps.sh  (+ make APP_DIR=app_modbus BUILD_DIR=build/modbus)
Kezzel is lehet: renode --console, majd a Renode-konzolon:
  include @NOTES/manual_test/_syms.resc   (a valtozocimek)  es  include @tests/manual/t1_rr.resc
A Modbus-szkriptet a  python tests/manual/gen_modbus.py  generalja.
