// ==== .__ct__16UISpinControllerFv @ 100761e0 ====

undefined4 * .debug::___ct__16UISpinControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = ppuVar1 + 0x660;
  *(undefined2 *)(param_1 + 1) = 99;
  *(undefined1 *)((int)param_1 + 0x76) = 1;
  *(undefined1 *)((int)param_1 + 0x77) = 1;
  *(undefined1 *)(param_1 + 0x1e) = 1;
  return param_1;
}


// ==== .__dt__16UISpinControllerFv @ 10076270 ====

undefined4 * .debug::___dt__16UISpinControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3d50;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16UISpinControllerFP5Thing @ 10076310 ====

undefined8 .debug::_PrivateChange__16UISpinControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  int iVar3;
  undefined8 uVar2;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  
  puVar1 = PTR_DAT_100ab360;
  dVar5 = (double)*(float *)PTR_DAT_100ab360;
  dVar6 = dVar5;
  dVar7 = dVar5;
  iVar3 = _GetCurrentKeyboardSnapShot();
  if (*(char *)(param_1 + 0x76) != '\0') {
    if ((*(byte *)(iVar3 + 5) & 1) == 0) {
      if ((*(byte *)(iVar3 + 4) >> 5 & 1) != 0) {
        dVar5 = -(double)*(float *)(puVar1 + 4);
      }
    }
    else {
      dVar5 = (double)*(float *)(puVar1 + 4);
    }
  }
  if (*(char *)(param_1 + 0x77) != '\0') {
    if ((*(byte *)(iVar3 + 5) >> 3 & 1) == 0) {
      if ((char)*(byte *)(iVar3 + 5) < '\0') {
        dVar6 = -(double)*(float *)(puVar1 + 4);
      }
    }
    else {
      dVar6 = (double)*(float *)(puVar1 + 4);
    }
  }
  if (*(char *)(param_1 + 0x78) != '\0') {
    if ((*(byte *)(iVar3 + 4) >> 2 & 1) == 0) {
      if (*(char *)(iVar3 + 3) < '\0') {
        dVar7 = -(double)*(float *)(puVar1 + 4);
      }
    }
    else {
      dVar7 = (double)*(float *)(puVar1 + 4);
    }
  }
  _RotateBy__5ThingFfff(dVar5,dVar6,dVar7,param_2);
  dVar4 = (double)*(float *)puVar1;
  if (((dVar4 == dVar5) && (dVar4 == dVar6)) && (dVar4 == dVar7)) {
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== .MakeObject__16UISpinControllerFP9WorldItem @ 10076490 ====

longlong .debug::_MakeObject__16UISpinControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x7a);
  if (lVar1 != 0) {
    ___ct__16UISpinControllerFv();
  }
  return lVar1;
}
