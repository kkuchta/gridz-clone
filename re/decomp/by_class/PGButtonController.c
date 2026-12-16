// ==== .__ct__18PGButtonControllerFv @ 1006aa20 ====

int * .debug::___ct__18PGButtonControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = (int)(ppuVar1 + 0x2e0);
  *(undefined2 *)(param_1 + 1) = 0x10;
  *(undefined1 *)((int)param_1 + 0x7e) = 1;
  *(undefined4 *)((int)param_1 + 0x76) = 0;
  *(undefined4 *)((int)param_1 + 0x7a) = 0;
  param_1[0x20] = 0;
  param_1[0x21] = 0;
  *(undefined1 *)(param_1 + 0x22) = 0xff;
  return param_1;
}


// ==== .__dt__18PGButtonControllerFv @ 1006aac0 ====

undefined4 * .debug::___dt__18PGButtonControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2f50;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__18PGButtonControllerFP9WorldItem @ 1006ab60 ====

longlong .debug::_MakeObject__18PGButtonControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x8a);
  if (lVar1 != 0) {
    ___ct__18PGButtonControllerFv();
  }
  return lVar1;
}


// ==== .SetBackFront__18PGButtonControllerFP5ThingP5Thing @ 1006abe0 ====

void .debug::_SetBackFront__18PGButtonControllerFP5ThingP5Thing
               (int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0x76) = param_2;
  *(undefined4 *)(param_1 + 0x7a) = param_3;
  return;
}


// ==== .SetTimer__18PGButtonControllerFl @ 1006ac30 ====

void .debug::_SetTimer__18PGButtonControllerFl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x80) = param_2;
  return;
}


// ==== .PrivateChange__18PGButtonControllerFP5Thing @ 1006ac70 ====

void .debug::_PrivateChange__18PGButtonControllerFP5Thing(int param_1,undefined8 param_2)

{
  byte bVar1;
  longlong lVar2;
  undefined **ppuVar3;
  int iVar4;
  
  ppuVar3 = &_toc;
  if (0 < (int)*(uint *)(param_1 + 0x80)) {
    lVar2 = (ulonglong)*(uint *)(param_1 + 0x80) - (ulonglong)DAT_100b8a5c;
    *(int *)(param_1 + 0x80) = (int)lVar2;
    if (lVar2 < 1) {
      *(undefined4 *)(param_1 + 0x80) = 0;
      ppuVar3 = &_toc;
      _OpenDoor__18PGButtonControllerFv();
    }
  }
  if (*(char *)(param_1 + 0x7e) != '\0') {
    if (*(char *)(param_1 + 0x88) != -1) {
      iVar4 = _GetCurrentKeyboardSnapShot();
      bVar1 = *(byte *)((int)ppuVar3 + *(byte *)(param_1 + 0x88) + 0x53c8);
      if (((int)(uint)*(byte *)(iVar4 + ((int)(uint)bVar1 >> 3)) >> (bVar1 & 7) & 1U) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        FUN_100a3200(param_1);
      }
    }
  }
  _PrivateChange__10ControllerFP5Thing(param_1,param_2);
  return;
}


// ==== .DoMethod__18PGButtonControllerFUlUl @ 1006ad80 ====

void .debug::_DoMethod__18PGButtonControllerFUlUl(undefined8 param_1,int param_2)

{
  if (param_2 == 0x532) {
    _StartButtonAnimation__13PowerGridGameFP18PGButtonController(DAT_100b7720,param_1);
  }
  else {
    _DoMethod__10ControllerFUlUl();
  }
  return;
}


// ==== .SetButtonKey__18PGButtonControllerFUc @ 1006ae00 ====

void .debug::_SetButtonKey__18PGButtonControllerFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x88) = param_2;
  return;
}


// ==== .ClickSelf__18PGButtonControllerFv @ 1006ae40 ====

void .debug::_ClickSelf__18PGButtonControllerFv(undefined8 param_1)

{
  undefined8 uVar1;
  int local_3c;
  
  _CheckState__10ControllerFs(param_1,0x579);
  _CheckState__10ControllerFs(param_1,0x57b);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  uVar1 = FUN_100a3200();
  if ((short)uVar1 != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
    FUN_100a3200(*(undefined4 *)(local_3c + 0x5350),uVar1);
  }
  return;
}


// ==== .OpenDoor__18PGButtonControllerFv @ 1006aef0 ====

void .debug::_OpenDoor__18PGButtonControllerFv(int param_1)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x7a) != 0) {
    _GetController__5ThingFv();
    sVar1 = _GetCurrentStateID__10ControllerFv();
    if (sVar1 == 1000) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x7a),0x7d1);
      if (*(int *)(param_1 + 0x76) != 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(int *)(param_1 + 0x76),0x7d1);
      }
    }
  }
  return;
}


// ==== .CloseDoor__18PGButtonControllerFv @ 1006afb0 ====

void .debug::_CloseDoor__18PGButtonControllerFv(int param_1)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x7a) != 0) {
    _GetController__5ThingFv();
    sVar1 = _GetCurrentStateID__10ControllerFv();
    if (sVar1 == 0x3eb) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x7a),0x7d2);
      if (*(int *)(param_1 + 0x76) != 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(int *)(param_1 + 0x76),0x7d2);
      }
    }
  }
  return;
}


// ==== .CheckButtonDoor__18PGButtonControllerFl @ 1006b070 ====

void .debug::_CheckButtonDoor__18PGButtonControllerFl(int param_1,int param_2)

{
  if (param_2 < *(int *)(param_1 + 0x84)) {
    _CloseDoor__18PGButtonControllerFv();
    *(undefined1 *)(param_1 + 0x7e) = 0;
  }
  else {
    _OpenDoor__18PGButtonControllerFv();
    *(undefined1 *)(param_1 + 0x7e) = 1;
  }
  return;
}


// ==== .SetPointsToUse__18PGButtonControllerFl @ 1006b100 ====

void .debug::_SetPointsToUse__18PGButtonControllerFl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x84) = param_2;
  return;
}


// ==== .IsButtonActive__18PGButtonControllerFv @ 1006b150 ====

undefined1 .debug::_IsButtonActive__18PGButtonControllerFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x7e);
}
