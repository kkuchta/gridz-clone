// ==== .__ct__15AIPGController2Fv @ 10060310 ====

undefined4 * .debug::___ct__15AIPGController2Fv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  int local_3c;
  
  ppuVar3 = &_toc;
  ___ct__14AIPGControllerFv();
  *param_1 = ppuVar3 + 0x184;
  *(undefined2 *)(param_1 + 0x36) = 0;
                    /* VCALL slot 0x60: AddToSceneAGL | CheckTileOwner | DoTurnRight | DrawDebugInfo
                       | MakeColorTable | ReadObjectsFromFile | SetConsoleState */
  FUN_100a3200(param_1);
  puVar2 = *(undefined4 **)(local_3c + -0x716c);
  *(undefined2 *)(param_1 + 0x33) = 4;
  uVar1 = *puVar2;
  *(undefined2 *)((int)param_1 + 0xd6) = 4;
  *(undefined1 *)((int)param_1 + 0xde) = 0;
  param_1[0x3b] = 0;
  param_1[0x3c] = 0;
  *(undefined2 *)(param_1 + 0x38) = 0;
  *(undefined4 *)((int)param_1 + 0xe2) = 0;
  *(undefined2 *)((int)param_1 + 0xea) = 900;
  *(undefined2 *)(param_1 + 0x37) = 0;
  *(undefined4 *)((int)param_1 + 0xe6) = uVar1;
  return param_1;
}


// ==== .__dt__15AIPGController2Fv @ 100603d0 ====

undefined4 * .debug::___dt__15AIPGController2Fv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b29e0;
    ___dt__14AIPGControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DoMethod__15AIPGController2FUlUl @ 10060460 ====

void .debug::_DoMethod__15AIPGController2FUlUl(void)

{
  return;
}


// ==== .BuildRobot__15AIPGController2FP5Things @ 100604a0 ====

longlong .debug::_BuildRobot__15AIPGController2FP5Things
                   (undefined8 param_1,longlong param_2,undefined8 param_3)

{
  undefined4 uVar1;
  undefined8 uVar2;
  char cVar4;
  undefined8 uVar3;
  longlong lVar5;
  undefined1 auStack_30 [48];
  
  uVar1 = DAT_100b7720;
  lVar5 = 0;
  if (param_2 == 0) {
    lVar5 = 0;
  }
  else {
    uVar2 = _GetOwner__11PieceSpriteFv(param_2);
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_30);
    cVar4 = _FindNearestActiveTile__5BoardFP5RwV3dssUc(DAT_100b8abc,auStack_30,uVar2,1,1);
    if (cVar4 == '\0') {
      cVar4 = _FindNearestActiveTile__5BoardFP5RwV3dssUc(DAT_100b8abc,auStack_30,uVar2,8,1);
      if (cVar4 != '\0') {
        uVar3 = _GetEnergyCost__13PowerGridGameFs(uVar1,param_3);
        cVar4 = _TakeEnergy__17PlayerPieceSpriteFUlUc(param_2,uVar3,0);
        if ((cVar4 != '\0') &&
           (lVar5 = _MakeRobot__13PowerGridGameFssP5RwV3dss(uVar1,param_3,uVar2,auStack_30,0,0),
           lVar5 == 0)) {
          _RestoreEnergy__17PlayerPieceSpriteFUl(param_2,uVar3);
        }
      }
    }
    else {
      uVar3 = _GetEnergyCost__13PowerGridGameFs(uVar1,param_3);
      cVar4 = _TakeEnergy__17PlayerPieceSpriteFUlUc(param_2,uVar3,0);
      if ((cVar4 != '\0') &&
         (lVar5 = _MakeRobot__13PowerGridGameFssP5RwV3dss(uVar1,param_3,uVar2,auStack_30,0,0),
         lVar5 == 0)) {
        _RestoreEnergy__17PlayerPieceSpriteFUl(param_2,uVar3);
      }
    }
  }
  return lVar5;
}


// ==== .DoTurnRight__15AIPGController2Fv @ 10060670 ====

/* WARNING: Removing unreachable block (ram,0x10060698) */

void .debug::_DoTurnRight__15AIPGController2Fv(int param_1)

{
  ushort uVar1;
  
  uVar1 = *(short *)(param_1 + 0xd8) + 1U & 3;
  *(ushort *)(param_1 + 0xd8) = uVar1;
  if (uVar1 == 2) {
    *(undefined2 *)(param_1 + 0xca) = 1;
    *(undefined2 *)(param_1 + 200) = 0;
  }
  else if (uVar1 < 2) {
    if (uVar1 == 0) {
      *(undefined2 *)(param_1 + 0xca) = 0xffff;
      *(undefined2 *)(param_1 + 200) = 0;
    }
    else {
      *(undefined2 *)(param_1 + 0xca) = 0;
      *(undefined2 *)(param_1 + 200) = 0xffff;
    }
  }
  else if (uVar1 < 4) {
    *(undefined2 *)(param_1 + 0xca) = 0;
    *(undefined2 *)(param_1 + 200) = 1;
  }
  *(undefined2 *)(param_1 + 0xcc) = 4;
  return;
}


// ==== .CheckMove__15AIPGController2FP5Thing @ 10060740 ====

void .debug::_CheckMove__15AIPGController2FP5Thing(int param_1,undefined8 param_2)

{
  longlong lVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  int iVar4;
  undefined1 auStack_20 [32];
  
  ppuVar2 = &_toc;
  *(undefined4 *)(param_1 + 0xec) = *(undefined4 *)(param_1 + 0xc0);
  *(undefined4 *)(param_1 + 0xf0) = *(undefined4 *)(param_1 + 0xc4);
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_20);
  uVar3 = _GetOwner__11PieceSpriteFv(param_2);
  iVar4 = _FindNearestActiveWall__5BoardFP5RwV3dssUc(ppuVar2[0x19bb],auStack_20,uVar3,5,0);
  if ((10 < *(short *)(param_1 + 0xdc) || iVar4 != 0) &&
     (lVar1 = (ulonglong)*(uint *)(param_1 + 0xe2) - ZEXT48(ppuVar2[0x19a3]),
     *(int *)(param_1 + 0xe2) = (int)lVar1, lVar1 < 1)) {
    _CheckState__10ControllerFs(param_1,0x84e);
  }
  if (*(short *)(param_1 + 0xe0) < 4) {
    if (*(short *)(param_1 + 0xe0) == 0) {
      _CheckState__10ControllerFs(param_1,0x84b);
    }
    else {
      _CheckState__10ControllerFs(param_1,0x84d);
    }
  }
  else {
    _CheckState__10ControllerFs(param_1,0x84f);
  }
  return;
}


// ==== .DoTurnLeft__15AIPGController2Fv @ 100608a0 ====

/* WARNING: Removing unreachable block (ram,0x100608c8) */

void .debug::_DoTurnLeft__15AIPGController2Fv(int param_1)

{
  ushort uVar1;
  
  uVar1 = *(short *)(param_1 + 0xd8) - 1U & 3;
  *(ushort *)(param_1 + 0xd8) = uVar1;
  if (uVar1 == 2) {
    *(undefined2 *)(param_1 + 0xca) = 1;
    *(undefined2 *)(param_1 + 200) = 0;
  }
  else if (uVar1 < 2) {
    if (uVar1 == 0) {
      *(undefined2 *)(param_1 + 0xca) = 0xffff;
      *(undefined2 *)(param_1 + 200) = 0;
    }
    else {
      *(undefined2 *)(param_1 + 0xca) = 0;
      *(undefined2 *)(param_1 + 200) = 0xffff;
    }
  }
  else if (uVar1 < 4) {
    *(undefined2 *)(param_1 + 0xca) = 0;
    *(undefined2 *)(param_1 + 200) = 1;
  }
  *(undefined2 *)(param_1 + 0xcc) = 4;
  return;
}


// ==== .PossibleTarget__15AIPGController2FP5Thing @ 10060970 ====

void .debug::_PossibleTarget__15AIPGController2FP5Thing(int param_1,longlong param_2)

{
  short sVar1;
  short sVar2;
  
  if ((param_2 != 0) && (*(int *)(param_1 + 0xc) != 0)) {
    sVar1 = _GetOwner__11PieceSpriteFv();
    sVar2 = _GetOwner__11PieceSpriteFv(param_2);
    if (sVar2 != sVar1) {
      _GetType__5ThingFv(param_2);
      *(short *)(param_1 + 0xe0) = *(short *)(param_1 + 0xe0) + 1;
    }
  }
  return;
}


// ==== .PrivateChange__15AIPGController2FP5Thing @ 10060a40 ====

void .debug::_PrivateChange__15AIPGController2FP5Thing(int param_1)

{
  _PrivateChange__14AIPGControllerFP5Thing();
  *(undefined2 *)(param_1 + 0xe0) = 0;
  return;
}


// ==== .CannotBuildPost__15AIPGController2Fv @ 10060ac0 ====

void .debug::_CannotBuildPost__15AIPGController2Fv(int param_1)

{
  short sVar1;
  
  sVar1 = *(short *)(param_1 + 0xda) + -1;
  *(short *)(param_1 + 0xda) = sVar1;
  if (sVar1 < 1) {
    *(undefined2 *)(param_1 + 0xcc) = 0;
    *(short *)(param_1 + 0xd6) = *(short *)(param_1 + 0xd6) + -1;
    *(undefined2 *)(param_1 + 0xda) = 4;
    *(bool *)(param_1 + 0xde) = *(char *)(param_1 + 0xde) == '\0';
    return;
  }
  return;
}


// ==== .StartNewBox__15AIPGController2FP17PlayerPieceSpriteP5Thing @ 10060b40 ====

void .debug::_StartNewBox__15AIPGController2FP17PlayerPieceSpriteP5Thing
               (int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined **ppuVar1;
  int local_30;
  int local_2c;
  float local_28;
  float local_24;
  float local_20;
  
  ppuVar1 = &_toc;
  *(undefined2 *)(param_1 + 0xd6) = 4;
  _CheckState__10ControllerFs(param_1,0x849);
  _FindFarthestEmptyPostPlace__5BoardFP5ThingPlPls(ppuVar1[0x19bb],param_3,&local_30,&local_2c,3);
  if ((local_30 != -1) && (local_2c != -1)) {
    *(int *)(param_1 + 0xc0) = local_30;
    *(int *)(param_1 + 0xc4) = local_2c;
  }
  _TileCorner2World((short)*(undefined4 *)(param_1 + 0xc0),(short)*(undefined4 *)(param_1 + 0xc4),
                    &local_28);
  _MoveTo__5ThingFfff((double)local_28,(double)local_24,(double)local_20,param_2);
  return;
}
