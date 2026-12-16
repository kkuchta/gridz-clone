// ==== .__ct__15TrailControllerFv @ 1006bb80 ====

int * .debug::___ct__15TrailControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = (int)(ppuVar1 + 0x33a);
  *(undefined2 *)(param_1 + 1) = 0x4c;
  *(undefined2 *)((int)param_1 + 0xa6) = 0;
  *(undefined1 *)(param_1 + 0x2a) = 0;
  *(undefined1 *)((int)param_1 + 0x12) = 1;
  return param_1;
}


// ==== .__dt__15TrailControllerFv @ 1006bc10 ====

undefined4 * .debug::___dt__15TrailControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b30b8;
    *(undefined2 *)((int)param_1 + 0xa6) = 0xffff;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetTicks__15TrailControllerFs @ 1006bcb0 ====

void .debug::_SetTicks__15TrailControllerFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0xa6) = param_2;
  return;
}


// ==== .PrivateChange__15TrailControllerFP5Thing @ 1006bcf0 ====

undefined8 .debug::_PrivateChange__15TrailControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  undefined **local_4c;
  undefined1 auStack_20 [4];
  float local_1c;
  
  ppuVar1 = &_toc;
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_20);
  if (*(float *)ppuVar1[-0x1c47] < local_1c) {
    _PrivateChange__16FollowControllerFP5Thing(param_1,param_2);
    if (*(char *)(param_1 + 0xa8) != '\0') {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      FUN_100a3200(param_1);
      ppuVar1 = local_4c;
    }
    if (0 < *(short *)(param_1 + 0xa6)) {
      *(short *)(param_1 + 0xa6) = *(short *)(param_1 + 0xa6) - (short)ppuVar1[0x19a3];
    }
    if (*(short *)(param_1 + 0xa6) < 1) {
      *(undefined2 *)(param_1 + 0xa6) = 0;
      _CheckState__10ControllerFs(param_1,0x6a5);
    }
    uVar2 = 1;
  }
  else {
    _CheckState__10ControllerFs(param_1,0x6ad);
    uVar2 = 0;
  }
  return uVar2;
}


// ==== .DoMethod__15TrailControllerFUlUl @ 1006be20 ====

void .debug::_DoMethod__15TrailControllerFUlUl(int param_1,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  if (param_2 == 0x4b3) {
    _SmokeUp__11TrailSpriteFP5Thing(uVar1);
    _ResetStateAndAnim__10ControllerFv(param_1);
    _NilTarget__16FollowControllerFv(param_1);
    _UseThing__5ThingFUc(uVar1,0);
  }
  else if ((param_2 < 0x4b3) && (param_2 == 700)) {
    _ResetStateAndAnim__10ControllerFv();
    _NilTarget__16FollowControllerFv(param_1);
    _UseThing__5ThingFUc(uVar1,0);
  }
  else {
    _DoMethod__10ControllerFUlUl(param_1);
  }
  return;
}


// ==== .UseGravity__15TrailControllerFUc @ 1006bf10 ====

void .debug::_UseGravity__15TrailControllerFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0xa8) = param_2;
  return;
}
