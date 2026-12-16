// ==== .__ct__5MakerFv @ 10007050 ====

undefined4 * .debug::___ct__5MakerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = ppuVar1 + -0xdca;
  *(undefined2 *)(param_1 + 1) = 0x6f;
  param_1[3] = 0;
  param_1[4] = 0;
  return param_1;
}


// ==== .__dt__5MakerFv @ 100070d0 ====

undefined4 * .debug::___dt__5MakerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aeca8;
    _DisposeCollections__5MakerFv();
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DisposeCollections__5MakerFv @ 10007170 ====

void .debug::_DisposeCollections__5MakerFv(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0xc),1);
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x10),1);
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  return;
}


// ==== .Init__5MakerFv @ 10007220 ====

void .debug::_Init__5MakerFv(void)

{
  _CreateCollections__5MakerFv();
  return;
}


// ==== .CreateCollections__5MakerFv @ 10007270 ====

void .debug::_CreateCollections__5MakerFv(int param_1)

{
  ulonglong uVar1;
  undefined2 uVar2;
  uint local_3c;
  
  if (*(int *)(param_1 + 0xc) == 0) {
    uVar1 = FUN_1009c350(0x28);
    if (uVar1 != 0) {
      ___ct__17OrderedCollectionFv();
    }
    *(int *)(param_1 + 0xc) = (int)uVar1;
    if ((uVar1 & 0xffffffff) == 0) {
      uVar2 = .glue::MemError();
      _ErrorTerminate(uVar2,(ulonglong)local_3c - 0x3714);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,0xf0);
    }
  }
  if (*(int *)(param_1 + 0x10) == 0) {
    uVar1 = FUN_1009c350(0x28);
    if (uVar1 != 0) {
      ___ct__17OrderedCollectionFv();
    }
    *(int *)(param_1 + 0x10) = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,0x39);
    }
  }
  return;
}


// ==== .Make__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem @ 10007390 ====

void .debug::_Make__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
               undefined4 *param_5,undefined4 *param_6,undefined8 param_7,undefined8 param_8)

{
  ulonglong uVar1;
  ulonglong uVar2;
  char *in_stack_00000038;
  undefined4 in_stack_0000003c;
  
  uVar1 = _MakeObject__5MakerFsP9WorldItem(param_4,param_7,in_stack_0000003c);
  uVar2 = _MakeObject__5MakerFsP9WorldItem(param_4,param_8,in_stack_0000003c);
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1);
    _MoveTo__5ThingFfff(param_1,param_2,param_3,uVar1);
    _BuildCollisionBox__5ThingFv(uVar1);
    if ((uVar2 & 0xffffffff) != 0) {
      _SetController__5ThingFP10Controller(uVar1,uVar2);
      if ((in_stack_00000038 != (char *)0x0) && (*in_stack_00000038 != '\0')) {
        _AddAnimationResources__10ControllerFPc(uVar2,in_stack_00000038);
        _AddStateResources__10ControllerFPc(uVar2,in_stack_00000038);
      }
    }
  }
  *param_5 = (int)uVar1;
  *param_6 = (int)uVar2;
  return;
}


// ==== .MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem @ 10007500 ====

void .debug::_MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
               undefined4 *param_5,undefined4 *param_6,undefined8 param_7,undefined8 param_8)

{
  ulonglong uVar1;
  ulonglong uVar2;
  char *in_stack_00000038;
  undefined4 in_stack_0000003c;
  
  if ((in_stack_00000038 != (char *)0x0) && (*in_stack_00000038 != '\0')) {
    uVar1 = _MakeObject__5MakerFsP9WorldItem(param_4,param_7,in_stack_0000003c);
    uVar2 = _MakeObject__5MakerFsP9WorldItem(param_4,param_8,in_stack_0000003c);
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
      FUN_100a3200(uVar1,in_stack_00000038);
      _MoveTo__5ThingFfff(param_1,param_2,param_3,uVar1);
      _BuildCollisionBox__5ThingFv(uVar1);
      if ((uVar2 & 0xffffffff) != 0) {
        _SetController__5ThingFP10Controller(uVar1,uVar2);
      }
    }
    *param_5 = (int)uVar1;
    *param_6 = (int)uVar2;
  }
  return;
}


// ==== .MakeObject__5MakerFsP9WorldItem @ 10007660 ====

undefined8
.debug::_MakeObject__5MakerFsP9WorldItem(int param_1,undefined2 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  char cVar2;
  undefined8 uVar3;
  int local_20 [8];
  
  uVar1 = ZEXT48(&_toc);
  uVar3 = 0;
  if (*(int *)(param_1 + 0xc) != 0) {
    cVar2 = _IsValidIndex__17OrderedCollectionFl(*(int *)(param_1 + 0xc),param_2);
    if (cVar2 == '\0') {
      _ErrorTerminate(param_2,uVar1 - 0x36e9);
    }
    else {
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xc),param_2,local_20);
      if (local_20[0] != 0) {
        uVar3 = FUN_100a3200(param_3);
      }
    }
  }
  return uVar3;
}


// ==== .AddClassType__5MakerFsPFP9WorldItem_P9GDCObject @ 10007750 ====

void .debug::_AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
               (int param_1,short param_2,ulonglong param_3)

{
  if (param_2 < 0xf0) {
    if (((param_3 & 0xffffffff) != 0) && (*(int *)(param_1 + 0xc) != 0)) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(*(int *)(param_1 + 0xc),param_3,param_2);
    }
  }
  else {
    _ErrorTerminate(param_2,&DAT_100aed08);
  }
  return;
}


// ==== .Reset__5MakerFv @ 10007800 ====

void .debug::_Reset__5MakerFv(int param_1)

{
  if (*(int *)(param_1 + 0x10) != 0) {
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
  }
  return;
}


// ==== .Make__5MakerFPP5ThingPP10ControllerssfffP10ControllerP9WorldItem @ 10007860 ====

void .debug::_Make__5MakerFPP5ThingPP10ControllerssfffP10ControllerP9WorldItem
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
               undefined4 *param_5,undefined4 *param_6,undefined8 param_7,undefined8 param_8)

{
  ulonglong uVar1;
  ulonglong uVar2;
  undefined4 in_stack_00000038;
  undefined4 in_stack_0000003c;
  
  uVar1 = _MakeObject__5MakerFsP9WorldItem(param_4,param_7,in_stack_0000003c);
  uVar2 = _MakeObject__5MakerFsP9WorldItem(param_4,param_8,in_stack_0000003c);
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1);
    _MoveTo__5ThingFfff(param_1,param_2,param_3,uVar1);
    _BuildCollisionBox__5ThingFv(uVar1);
    if ((uVar2 & 0xffffffff) != 0) {
      _SetController__5ThingFP10Controller(uVar1,uVar2);
      _AddAnimationResources__10ControllerFP10Controller(uVar2,in_stack_00000038);
      _AddStateResources__10ControllerFP10Controller(uVar2,in_stack_00000038);
    }
  }
  *param_5 = (int)uVar1;
  *param_6 = (int)uVar2;
  return;
}
