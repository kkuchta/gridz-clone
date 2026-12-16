// ==== .__ct__16FollowControllerFv @ 10076510 ====

int * .debug::___ct__16FollowControllerFv(int *param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  
  puVar2 = PTR_DAT_100ab364;
  ppuVar3 = &_toc;
  ___ct__14SpinControllerFv();
  iVar1 = *(int *)puVar2;
  *param_1 = (int)(ppuVar3 + 0x670);
  *(undefined2 *)(param_1 + 1) = 0x2a;
  *(undefined4 *)((int)param_1 + 0x7e) = 0;
  *(undefined2 *)((int)param_1 + 0x82) = 0;
  *(undefined1 *)(param_1 + 0x28) = 0;
  *(undefined1 *)((int)param_1 + 0xa2) = 0;
  *(undefined1 *)((int)param_1 + 0xa3) = 0;
  *(undefined1 *)((int)param_1 + 0xa1) = 1;
  *(undefined1 *)(param_1 + 0x29) = 0;
  param_1[0x22] = iVar1;
  param_1[0x23] = iVar1;
  param_1[0x24] = iVar1;
  param_1[0x25] = iVar1;
  param_1[0x26] = iVar1;
  param_1[0x27] = iVar1;
  return param_1;
}


// ==== .__dt__16FollowControllerFv @ 100765d0 ====

undefined4 * .debug::___dt__16FollowControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3d90;
    ___dt__14SpinControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetTarget__16FollowControllerFP5Thing @ 10076670 ====

void .debug::_SetTarget__16FollowControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined2 uVar1;
  
  *(int *)(param_1 + 0x7e) = (int)param_2;
  if ((int)param_2 == 0) {
    *(undefined2 *)(param_1 + 0x82) = 0;
  }
  else {
    uVar1 = _GetObjectID__9GDCObjectFv(param_2);
    *(undefined2 *)(param_1 + 0x82) = uVar1;
  }
  return;
}


// ==== .SetFollowDistance__16FollowControllerFfff @ 10076700 ====

void .debug::_SetFollowDistance__16FollowControllerFfff
               (double param_1,double param_2,double param_3,int param_4)

{
  *(float *)(param_4 + 0x88) = (float)param_1;
  *(float *)(param_4 + 0x8c) = (float)param_2;
  *(float *)(param_4 + 0x90) = (float)param_3;
  return;
}


// ==== .FollowTargetFacing__16FollowControllerFUc @ 10076750 ====

void .debug::_FollowTargetFacing__16FollowControllerFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0xa0) = param_2;
  return;
}


// ==== .MatchTargetRotation__16FollowControllerFP5Thing @ 100767a0 ====

void .debug::_MatchTargetRotation__16FollowControllerFP5Thing(int param_1,undefined8 param_2)

{
  if (*(char *)(param_1 + 0xa0) != '\0') {
    _RotateTo__5ThingFP5Thing(param_2,*(undefined4 *)(param_1 + 0x7e));
    _RotateBy__5ThingFfff
              ((double)*(float *)(param_1 + 0x94),(double)*(float *)(param_1 + 0x98),
               (double)*(float *)(param_1 + 0x9c),param_2);
  }
  return;
}


// ==== .PrivateChange__16FollowControllerFP5Thing @ 10076850 ====

bool .debug::_PrivateChange__16FollowControllerFP5Thing(int param_1,undefined8 param_2)

{
  bool bVar1;
  
  _CheckTarget__16FollowControllerFv();
  bVar1 = *(int *)(param_1 + 0x7e) != 0;
  if (bVar1) {
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
    FUN_100a3200(param_1,param_2);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    FUN_100a3200(param_1,param_2);
  }
  return bVar1;
}


// ==== .SetFollowPosition__16FollowControllerFP5Thing @ 10076920 ====

void .debug::_SetFollowPosition__16FollowControllerFP5Thing(int param_1,undefined8 param_2)

{
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  
  if (*(char *)(param_1 + 0xa1) != '\0') {
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x7e),&local_30);
    if (*(char *)(param_1 + 0xa4) == '\0') {
      _MoveTo__5ThingFfff((double)(local_30 + *(float *)(param_1 + 0x88)),
                          (double)(local_2c + *(float *)(param_1 + 0x8c)),
                          (double)(local_28 + *(float *)(param_1 + 0x90)),param_2);
    }
    else {
      _MoveTo__5ThingFfff((double)local_30,(double)local_2c,(double)local_28,param_2);
      _GetRotation__5ThingFP5RwV3d(param_2,&local_24);
      _RotateTo__5ThingFP5Thing(param_2,*(undefined4 *)(param_1 + 0x7e));
      _MoveBy__5ThingFfffUc
                ((double)*(float *)(param_1 + 0x88),(double)*(float *)(param_1 + 0x8c),
                 (double)*(float *)(param_1 + 0x90),param_2);
      _RotateTo__5ThingFfff((double)local_24,(double)local_20,(double)local_1c,param_2);
    }
  }
  return;
}


// ==== .FollowTargetPosition__16FollowControllerFUc @ 10076a60 ====

void .debug::_FollowTargetPosition__16FollowControllerFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0xa1) = param_2;
  return;
}


// ==== .RotateAroundTarget__16FollowControllerFUc @ 10076ab0 ====

void .debug::_RotateAroundTarget__16FollowControllerFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0xa4) = param_2;
  return;
}


// ==== .SetFollowRotation__16FollowControllerFfff @ 10076b00 ====

void .debug::_SetFollowRotation__16FollowControllerFfff
               (double param_1,double param_2,double param_3,int param_4)

{
  *(float *)(param_4 + 0x94) = (float)param_1;
  *(float *)(param_4 + 0x98) = (float)param_2;
  *(float *)(param_4 + 0x9c) = (float)param_3;
  return;
}


// ==== .GetTarget__16FollowControllerFv @ 10076b50 ====

undefined4 .debug::_GetTarget__16FollowControllerFv(int param_1)

{
  _CheckTarget__16FollowControllerFv();
  return *(undefined4 *)(param_1 + 0x7e);
}


// ==== .PossibleTarget__16FollowControllerFP5Thing @ 10076bc0 ====

void .debug::_PossibleTarget__16FollowControllerFP5Thing(int param_1,undefined8 param_2)

{
  double dVar1;
  undefined1 auStack_40 [12];
  undefined1 auStack_34 [52];
  
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) == 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(param_1,param_2);
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_40);
    dVar1 = (double)_GetDistanceTo__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_40);
    *(float *)(param_1 + 0x84) = (float)dVar1;
  }
  else {
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_34);
    dVar1 = (double)_GetDistanceTo__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_34);
    dVar1 = (double)(float)dVar1;
    if (dVar1 < (double)*(float *)(param_1 + 0x84)) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(param_1,param_2);
      *(float *)(param_1 + 0x84) = (float)dVar1;
    }
  }
  return;
}


// ==== .MakeObject__16FollowControllerFP9WorldItem @ 10076ce0 ====

longlong .debug::_MakeObject__16FollowControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__16FollowControllerFv();
  }
  return lVar1;
}


// ==== .WriteController__16FollowControllerFP13WorldItemLists @ 10076d60 ====

void .debug::_WriteController__16FollowControllerFP13WorldItemLists
               (int param_1,int param_2,short param_3)

{
  int iVar2;
  undefined8 uVar1;
  
  _WriteController__10ControllerFP13WorldItemLists();
  iVar2 = param_2 + param_3 * 0x54;
  *(undefined1 *)(iVar2 + 0x54) = *(undefined1 *)(param_1 + 0xa0);
  *(undefined1 *)(iVar2 + 0x55) = *(undefined1 *)(param_1 + 0xa4);
  *(undefined1 *)(iVar2 + 0x56) = *(undefined1 *)(param_1 + 0xa1);
  uVar1 = _GetObjectID__9GDCObjectFv(*(undefined4 *)(param_1 + 0x7e));
  param_2 = param_2 + param_3 * 0x54;
  *(ushort *)(param_2 + 0x52) = (ushort)uVar1 | 0x4000;
  uVar1 = _StoreValueAsFixed((double)*(float *)(param_1 + 0x88),uVar1,param_2 + 0x46);
  uVar1 = _StoreValueAsFixed((double)*(float *)(param_1 + 0x8c),uVar1,param_2 + 0x4a);
  _StoreValueAsFixed((double)*(float *)(param_1 + 0x90),uVar1,param_2 + 0x4e);
  return;
}


// ==== .InitFromItem__16FollowControllerFP9WorldItem @ 10076e60 ====

void .debug::_InitFromItem__16FollowControllerFP9WorldItem(int param_1,int param_2)

{
  double dVar1;
  
  *(undefined1 *)(param_1 + 0xa0) = *(undefined1 *)(param_2 + 0x50);
  *(undefined1 *)(param_1 + 0xa4) = *(undefined1 *)(param_2 + 0x51);
  *(undefined1 *)(param_1 + 0xa1) = *(undefined1 *)(param_2 + 0x52);
  *(undefined2 *)(param_1 + 0x82) = *(undefined2 *)(param_2 + 0x4e);
  dVar1 = (double)_LoadValueFromFixed(param_2 + 0x42);
  *(float *)(param_1 + 0x88) = (float)dVar1;
  dVar1 = (double)_LoadValueFromFixed(param_2 + 0x46);
  *(float *)(param_1 + 0x8c) = (float)dVar1;
  dVar1 = (double)_LoadValueFromFixed(param_2 + 0x4a);
  *(float *)(param_1 + 0x90) = (float)dVar1;
  return;
}


// ==== .NilTarget__16FollowControllerFv @ 10076f30 ====

void .debug::_NilTarget__16FollowControllerFv(int param_1)

{
  *(undefined4 *)(param_1 + 0x7e) = 0;
  *(undefined2 *)(param_1 + 0x82) = 0;
  return;
}


// ==== .SurfaceCheck__16FollowControllerFv @ 10076f80 ====

void .debug::_SurfaceCheck__16FollowControllerFv(int param_1)

{
  int iVar1;
  undefined *puVar2;
  double dVar3;
  undefined1 auStack_40 [4];
  float local_3c;
  undefined1 auStack_34 [12];
  float local_28;
  float local_24;
  float local_20;
  
  puVar2 = PTR_DAT_100ab364;
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 != 0) {
    _GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d(iVar1,auStack_40,auStack_34);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200(iVar1);
    _GetPosition__5ThingFP5RwV3d(iVar1,&local_28);
    dVar3 = (double)local_3c;
    if (*(float *)puVar2 <= (float)((double)local_24 - dVar3)) {
      if (*(float *)(puVar2 + 4) < (float)((double)local_24 - dVar3)) {
        _CheckState__10ControllerFs(param_1,0x25b);
      }
      else {
        _MoveTo__5ThingFfff((double)local_28,dVar3,(double)local_20,iVar1);
        _CheckState__10ControllerFs(param_1,0x259);
      }
    }
    else {
      _MoveTo__5ThingFfff((double)local_28,dVar3,(double)local_20,iVar1);
      _CheckState__10ControllerFs(param_1,0x25a);
    }
  }
  return;
}


// ==== .CheckTarget__16FollowControllerFv @ 100770c0 ====

void .debug::_CheckTarget__16FollowControllerFv(int param_1)

{
  char cVar1;
  
  cVar1 = _ValidateObjectID__FP9GDCObjects
                    (*(undefined4 *)(param_1 + 0x7e),*(undefined2 *)(param_1 + 0x82));
  if (cVar1 == '\0') {
    *(undefined4 *)(param_1 + 0x7e) = 0;
    *(undefined2 *)(param_1 + 0x82) = 0xffff;
  }
  return;
}


// ==== .DoMethod__16FollowControllerFUlUl @ 10077150 ====

void .debug::_DoMethod__16FollowControllerFUlUl(int param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar2;
  ulonglong uVar1;
  int iVar3;
  
  iVar3 = (int)param_2;
  if (iVar3 != 0x70) {
    if (iVar3 < 0x70) {
      if (0x6e < iVar3) {
        cVar2 = _CheckTarget__16FollowControllerFv();
        if (cVar2 == '\0') {
          return;
        }
        uVar1 = _GetController__5ThingFv(*(undefined4 *)(param_1 + 0x7e));
        if ((uVar1 & 0xffffffff) == 0) {
          return;
        }
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
        FUN_100a3200(uVar1,param_3,0);
        return;
      }
    }
    else if (iVar3 < 0x72) {
      cVar2 = _CheckTarget__16FollowControllerFv();
      if (cVar2 == '\0') {
        return;
      }
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x7e),(short)param_3);
      return;
    }
  }
  _DoMethod__14SpinControllerFUlUl(param_1,param_2,param_3);
  return;
}
