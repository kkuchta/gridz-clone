// ==== .__ct__10BackgroundFv @ 1008fa80 ====

int * .debug::___ct__10BackgroundFv(int *param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  double dVar3;
  
  puVar1 = PTR_DAT_100ab430;
  ppuVar2 = &_toc;
  ___ct__5ThingFv();
  dVar3 = (double)*(float *)puVar1;
  *param_1 = (int)(ppuVar2 + 0xc52);
  *(undefined2 *)(param_1 + 1) = 0x88;
  *(undefined4 *)((int)param_1 + 0xf2) = 0;
  *(undefined2 *)(param_1 + 0x45) = 0;
  *(undefined2 *)((int)param_1 + 0xf6) = 0;
  *(undefined1 *)((int)param_1 + 0x27) = 1;
  param_1[0x3e] = 0;
  *(undefined2 *)(param_1 + 0x3f) = 0;
  *(undefined1 *)((int)param_1 + 0x116) = 0;
  *(undefined1 *)((int)param_1 + 0x117) = 0;
  _SetVector(dVar3,dVar3,dVar3,(int)param_1 + 0xfe);
  *(undefined2 *)((int)param_1 + 0x10a) = 0x11;
  return param_1;
}


// ==== .__dt__10BackgroundFv @ 1008fb40 ====

undefined4 * .debug::___dt__10BackgroundFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5518;
    ___dt__5ThingFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__10BackgroundFP6Camera @ 1008fbd0 ====

void .debug::_AddToScene__10BackgroundFP6Camera(int param_1,undefined8 param_2)

{
  float fVar1;
  float fVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  int local_5c;
  
  if (*(int *)(param_1 + 0xf2) != 0) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
    uVar3 = FUN_100a3200(param_2);
    fVar1 = *(float *)(param_1 + 0x7c);
    fVar2 = *(float *)(param_1 + 0x80);
    uVar4 = FUN_100a3200(uVar3,*(undefined2 *)(param_1 + 0xfc));
    *(int *)(param_1 + 0xf8) = (int)uVar4;
    if ((uVar4 & 0xffffffff) != 0) {
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
      FUN_100a3200((double)*(float *)(*(int *)(local_5c + -0x6fa0) + 4),
                   *(undefined4 *)(param_1 + 0xf2),uVar4,*(undefined2 *)(param_1 + 0xf6),
                   CONCAT22((short)(int)fVar2,(short)(int)fVar1),*(undefined2 *)(param_1 + 0x114),
                   *(undefined1 *)(param_1 + 0x116),*(undefined1 *)(param_1 + 0x117),
                   *(undefined2 *)(param_1 + 0x10a));
    }
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(*(undefined4 *)(local_5c + 0x5350),param_1,param_1 + 0x10c);
  }
  return;
}


// ==== .InitFromFile__10BackgroundFPc @ 1008fd00 ====

void .debug::_InitFromFile__10BackgroundFPc(undefined8 param_1,undefined8 param_2)

{
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200();
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
  FUN_100a3200(param_1,param_2);
  return;
}


// ==== .SetField__10BackgroundFs @ 1008fd90 ====

void .debug::_SetField__10BackgroundFs(int param_1,undefined2 param_2)

{
  ulonglong uVar1;
  undefined4 uVar2;
  
  *(undefined2 *)(param_1 + 0xfc) = param_2;
  if ((DAT_100b7720 != 0) && (uVar1 = _GetScene__4GameFv(), (uVar1 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
    uVar2 = FUN_100a3200(uVar1,*(undefined2 *)(param_1 + 0xfc));
    *(undefined4 *)(param_1 + 0xf8) = uVar2;
  }
  return;
}


// ==== .Project__10BackgroundFP6Camera @ 1008fe20 ====

void .debug::_Project__10BackgroundFP6Camera(int param_1)

{
  *(undefined4 *)(param_1 + 0x7c) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x80) = *(undefined4 *)(param_1 + 0x68);
  *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(param_1 + 0x6c);
  return;
}


// ==== .SetTransferMode__10BackgroundFs @ 1008fe70 ====

void .debug::_SetTransferMode__10BackgroundFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0xf6) = param_2;
  return;
}


// ==== .ChangeFrame__10BackgroundFUl @ 1008feb0 ====

undefined2 .debug::_ChangeFrame__10BackgroundFUl(int param_1,undefined8 param_2)

{
  if (*(int *)(param_1 + 0xf2) != 0) {
    _ChangeFrame__9AnimWorldFPsfsPUcPUcUl
              ((double)*(float *)PTR_DAT_100ab430,*(int *)(param_1 + 0xf2),param_1 + 0x114,
               PTR_DAT_100ab430,0,param_1 + 0x116,param_1 + 0x117,param_2);
  }
  return *(undefined2 *)(param_1 + 0x114);
}


// ==== .BuildAnimationSequence__10BackgroundFs @ 1008ff40 ====

void .debug::_BuildAnimationSequence__10BackgroundFs(void)

{
  return;
}


// ==== .SetFrame__10BackgroundFss @ 1008ff80 ====

undefined2 .debug::_SetFrame__10BackgroundFss(int param_1,undefined2 param_2,short param_3)

{
  *(undefined2 *)(param_1 + 0x114) = param_2;
  if (param_3 != -1) {
    *(short *)(param_1 + 0xf6) = param_3;
  }
  if (*(int *)(param_1 + 0xf2) != 0) {
    _ChangeFrame__9AnimWorldFPsfsPUcPUc
              ((double)*(float *)PTR_DAT_100ab430,*(int *)(param_1 + 0xf2),param_1 + 0x114,
               PTR_DAT_100ab430,0,param_1 + 0x116,param_1 + 0x117);
  }
  return *(undefined2 *)(param_1 + 0x114);
}


// ==== .SetAnimation__10BackgroundFPc @ 10090020 ====

undefined4 .debug::_SetAnimation__10BackgroundFPc(int param_1,char *param_2)

{
  int iVar2;
  undefined8 uVar1;
  
  if (*param_2 == '\0') {
    *(undefined4 *)(param_1 + 0xf2) = 0;
  }
  else {
    iVar2 = _GetMultiWorld__10MultiWorldFPc(param_2);
    *(int *)(param_1 + 0xf2) = iVar2;
    if (iVar2 != 0) {
      uVar1 = _GetNumFrames__9OffScreenFv();
                    /* VCALL slot 0x68: BuildAnimationSequence | CannotBuildPost | DoTurnLeft |
                       HandleOptionMenu | OffsetToView | PaintRect | UseWindow */
      FUN_100a3200(param_1,uVar1);
    }
  }
  return *(undefined4 *)(param_1 + 0xf2);
}


// ==== .SetAnimation__10BackgroundFP9AnimWorld @ 100900d0 ====

undefined4 .debug::_SetAnimation__10BackgroundFP9AnimWorld(int param_1,ulonglong param_2)

{
  undefined8 uVar1;
  
  *(int *)(param_1 + 0xf2) = (int)param_2;
  if ((param_2 & 0xffffffff) != 0) {
    uVar1 = _GetNumFrames__9OffScreenFv(param_2);
                    /* VCALL slot 0x68: BuildAnimationSequence | CannotBuildPost | DoTurnLeft |
                       HandleOptionMenu | OffsetToView | PaintRect | UseWindow */
    FUN_100a3200(param_1,uVar1);
  }
  return *(undefined4 *)(param_1 + 0xf2);
}


// ==== .SetPositioningMode__10BackgroundFs @ 10090170 ====

void .debug::_SetPositioningMode__10BackgroundFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x10a) = param_2;
  return;
}


// ==== .GetAnimationFrameCount__10BackgroundFv @ 100901b0 ====

undefined8 .debug::_GetAnimationFrameCount__10BackgroundFv(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0xf2) != 0) {
    uVar1 = _GetNumFrames__9OffScreenFv();
  }
  return uVar1;
}


// ==== .Init__10BackgroundFv @ 10090230 ====

void .debug::_Init__10BackgroundFv(int param_1)

{
  _Init__5ThingFv();
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
  FUN_100a3200(param_1,*(undefined2 *)(param_1 + 0xfc));
  return;
}


// ==== .GetField__10BackgroundFv @ 100902a0 ====

undefined2 .debug::_GetField__10BackgroundFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0xfc);
}


// ==== .WriteTheThing__10BackgroundFP13WorldItemList @ 100902e0 ====

undefined8 .debug::_WriteTheThing__10BackgroundFP13WorldItemList(int param_1,int param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  int iVar3;
  
  uVar1 = _WriteTheThing__5ThingFP13WorldItemList();
  if (0 < (short)uVar1) {
    iVar3 = (short)uVar1 * 0x54;
    if (*(char *)(param_2 + iVar3 + 0x21) == '\0') {
      if ((*(int *)(param_1 + 0xf2) != 0) && (lVar2 = _GetImageFileName__9OffScreenFv(), lVar2 != 0)
         ) {
        FUN_100a0700(param_2 + iVar3 + 0x21);
      }
    }
  }
  return uVar1;
}


// ==== .InitFromFile__10BackgroundFs @ 100903c0 ====

void .debug::_InitFromFile__10BackgroundFs(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  undefined1 auStack_110 [272];
  
  uVar1 = _GetArtFiles__4GameFv(DAT_100b7720);
  .glue::GetIndString(auStack_110,uVar1,param_2);
  _p2cstr(auStack_110);
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_1);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
  FUN_100a3200(param_1,auStack_110);
  return;
}


// ==== .MakeObject__10BackgroundFP9WorldItem @ 10090480 ====

longlong .debug::_MakeObject__10BackgroundFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x118);
  if (lVar1 != 0) {
    ___ct__10BackgroundFv();
  }
  return lVar1;
}


// ==== .GetAnimation__10BackgroundFv @ 10090500 ====

undefined4 .debug::_GetAnimation__10BackgroundFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xf2);
}


// ==== .PointOverThing__10BackgroundFll @ 10090540 ====

int .debug::_PointOverThing__10BackgroundFll(int param_1,undefined8 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uStack0000001c;
  
  uStack0000001c = (undefined4)param_2;
  iVar2 = 0;
  if ((*(int *)(param_1 + 0x20) != -1) &&
     (cVar1 = .glue::PtInRect(param_2,param_1 + 0x10c), cVar1 != '\0')) {
    iVar2 = param_1;
  }
  return iVar2;
}


// ==== .GetTransferMode__10BackgroundFv @ 100905e0 ====

undefined2 .debug::_GetTransferMode__10BackgroundFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0xf6);
}


// ==== .AddToSceneAGL__10BackgroundFP6Camera @ 10090620 ====

void .debug::_AddToSceneAGL__10BackgroundFP6Camera(void)

{
  return;
}


// ==== .DrawAGLTexture__10BackgroundFP6Camera @ 10090660 ====

void .debug::_DrawAGLTexture__10BackgroundFP6Camera(void)

{
  return;
}
