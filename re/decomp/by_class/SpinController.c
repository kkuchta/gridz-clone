// ==== .__ct__14SpinControllerFv @ 1006fe80 ====

int * .debug::___ct__14SpinControllerFv(int *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__10ControllerFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c32];
  *param_1 = (int)(ppuVar3 + 0x4f6);
  uVar1 = *puVar2;
  *(undefined2 *)(param_1 + 1) = 0x25;
  *(undefined4 *)((int)param_1 + 0x76) = uVar1;
  *(undefined1 *)((int)param_1 + 0x7a) = 0;
  *(undefined1 *)((int)param_1 + 0x7b) = 1;
  *(undefined1 *)(param_1 + 0x1f) = 0;
  return param_1;
}


// ==== .__dt__14SpinControllerFv @ 1006ff10 ====

undefined4 * .debug::___dt__14SpinControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b37a8;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__14SpinControllerFP5Thing @ 1006ffa0 ====

bool .debug::_PrivateChange__14SpinControllerFP5Thing(int param_1,undefined8 param_2)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  bVar1 = *(char *)(param_1 + 0x7a) == '\0';
  if (bVar1) {
    fVar4 = *(float *)(PTR_DAT_100ab308 + 4);
  }
  else {
    fVar4 = (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)PTR_DAT_100ab304) *
            *(float *)(param_1 + 0x76);
  }
  bVar2 = *(char *)(param_1 + 0x7b) == '\0';
  if (bVar2) {
    fVar5 = *(float *)(PTR_DAT_100ab308 + 4);
  }
  else {
    fVar5 = (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)PTR_DAT_100ab304) *
            *(float *)(param_1 + 0x76);
  }
  bVar3 = *(char *)(param_1 + 0x7c) == '\0';
  if (bVar3) {
    fVar6 = *(float *)(PTR_DAT_100ab308 + 4);
  }
  else {
    fVar6 = (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)PTR_DAT_100ab304) *
            *(float *)(param_1 + 0x76);
  }
  _RotateBy__5ThingFfff((double)fVar4,(double)fVar5,(double)fVar6,param_2);
  return !bVar3 || (!bVar2 || !bVar1);
}


// ==== .MakeObject__14SpinControllerFP9WorldItem @ 100700e0 ====

longlong .debug::_MakeObject__14SpinControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x7e);
  if (lVar1 != 0) {
    ___ct__14SpinControllerFv();
  }
  return lVar1;
}


// ==== .SetSpinRate__14SpinControllerFf @ 10070160 ====

void .debug::_SetSpinRate__14SpinControllerFf(double param_1,int param_2)

{
  *(float *)(param_2 + 0x76) = (float)param_1;
  return;
}


// ==== .DoMethod__14SpinControllerFUlUl @ 100701a0 ====

void .debug::_DoMethod__14SpinControllerFUlUl(undefined8 param_1,int param_2,int param_3)

{
  if (param_2 == 0x7d) {
    _SetSpinRate__14SpinControllerFf((double)*(float *)(PTR_DAT_100ab308 + 4));
  }
  else if ((param_2 < 0x7d) && (0x7b < param_2)) {
    if (param_3 == 0) {
      _SetSpinRate__14SpinControllerFf((double)*(float *)(PTR_DAT_100ab308 + 8));
    }
    else {
      _SetSpinRate__14SpinControllerFf
                ((double)(float)((double)CONCAT44(0x43300000,param_3) - *(double *)PTR_DAT_100ab304)
                );
    }
  }
  else {
    _DoMethod__10ControllerFUlUl();
  }
  return;
}
