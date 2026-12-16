// ==== .__ct__16UIGroundLocationFv @ 10073b70 ====

int * .debug::___ct__16UIGroundLocationFv(int *param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  double dVar4;
  
  puVar2 = PTR_DAT_100ab344;
  ppuVar3 = &_toc;
  ___ct__18UIXhairsControllerFv();
  dVar4 = (double)*(float *)puVar2;
  *param_1 = (int)(ppuVar3 + 0x5f4);
  _SetVector(dVar4,dVar4,dVar4,param_1 + 0x2d);
  dVar4 = (double)*(float *)puVar2;
  _SetVector(dVar4,dVar4,dVar4,param_1 + 0x30);
  dVar4 = (double)*(float *)puVar2;
  _SetVector(dVar4,dVar4,dVar4,param_1 + 0x33);
  iVar1 = *(int *)puVar2;
  param_1[0x38] = 0;
  param_1[0x39] = 0;
  *(undefined1 *)(param_1 + 0x3a) = 0;
  *(undefined1 *)((int)param_1 + 0xea) = 0;
  param_1[0x36] = iVar1;
  *(undefined2 *)((int)param_1 + 0xde) = 0;
  *(undefined2 *)(param_1 + 0x37) = 0;
  return param_1;
}


// ==== .__dt__16UIGroundLocationFv @ 10073c60 ====

undefined4 * .debug::___dt__16UIGroundLocationFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3ba0;
    ___dt__18UIXhairsControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16UIGroundLocationFP5Thing @ 10073d00 ====

undefined8 .debug::_PrivateChange__16UIGroundLocationFP5Thing(int param_1,undefined8 param_2)

{
  float fVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  char cVar4;
  undefined8 uVar5;
  double dVar6;
  double dVar7;
  int local_8c;
  undefined1 auStack_60 [2];
  short local_5e;
  undefined2 local_5c;
  undefined2 local_5a;
  undefined1 auStack_58 [4];
  float local_54;
  undefined1 auStack_4c [4];
  float local_48;
  
  ppuVar2 = &_toc;
  uVar5 = 0;
  *(int *)(param_1 + 0xec) = *(int *)(param_1 + 0xec) + DAT_100b8a5c;
  uVar3 = _PrivateChange__16FollowControllerFP5Thing();
  _GetCurrentMouseLoc__4GameFv(&local_5c,ppuVar2[0x14d4]);
  *(undefined2 *)(param_1 + 0xdc) = local_5c;
  *(undefined2 *)(param_1 + 0xde) = local_5a;
  cVar4 = _IsPointInView__9HalfSceneFP5Point(*(undefined4 *)(param_1 + 0xa6),param_1 + 0xdc);
  if ((((*(char *)(param_1 + 0xea) == '\0') && (cVar4 != '\0')) &&
      (0x37 < *(short *)(param_1 + 0xdc))) && (0 < *(short *)(param_1 + 0xde))) {
    *(undefined1 *)(param_1 + 0xe9) = 1;
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_58);
    _GetRotation__5ThingFP5RwV3d(param_2,auStack_4c);
    _FastCosDegrees((double)local_48);
    _FastSinDegrees((double)local_48);
    dVar7 = (double)((-local_54 * (float)ppuVar2[0x14e4] * DAT_100b7758) / DAT_100b775c);
    FUN_100a3200(*(undefined4 *)(param_1 + 0xa6),auStack_60);
    dVar6 = **(double **)(local_8c + -0x7090);
    *(float *)(param_1 + 0xb8) = -local_54;
    fVar1 = (float)(dVar7 / (double)(float)((double)CONCAT44(0x43300000,
                                                             (int)*(short *)(param_1 + 0xdc) + 1U ^
                                                             0x80000000) - dVar6));
    *(float *)(param_1 + 0xbc) = fVar1;
    fVar1 = ((fVar1 * DAT_100b775c) / DAT_100b7758) *
            (float)((double)CONCAT44(0x43300000,
                                     (int)*(short *)(param_1 + 0xde) - (int)local_5e ^ 0x80000000) -
                   dVar6);
    *(float *)(param_1 + 0xb4) = fVar1;
    fVar1 = fVar1 / *(float *)(local_8c + 0x5394);
    *(float *)(param_1 + 0xb4) = fVar1;
    _MoveBy__5ThingFfffUc
              ((double)fVar1,(double)*(float *)(param_1 + 0xb8),(double)*(float *)(param_1 + 0xbc),
               param_2);
    uVar5 = 1;
  }
  else {
    *(undefined1 *)(param_1 + 0xe9) = 0;
  }
  if (*(char *)(param_1 + 0xe8) != '\0') {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
    FUN_100a3200(param_1,0);
  }
  _SetCheckMouse__9HalfSceneFUc(*(undefined4 *)(param_1 + 0xa6),uVar5);
  return uVar3;
}


// ==== .DrawDebugInfo__16UIGroundLocationFP6Window @ 10073f60 ====

void .debug::_DrawDebugInfo__16UIGroundLocationFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xcc) >> 0x20);
  FUN_100a05e0(auStack_110,s__s_____8_4f_100b3c00,s_Drag_Distance_X_100b3c0c,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xcc) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xd0) >> 0x20);
  FUN_100a05e0(auStack_110,s__s_____8_4f_100b3c00,s_Drag_Distance_Y_100b3c1c,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xd0) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xd4) >> 0x20);
  FUN_100a05e0(auStack_110,s__s_____8_4f_100b3c00,s_Drag_Distance_Z_100b3c2c,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xd4) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xd8) >> 0x20);
  FUN_100a05e0(auStack_110,s__s_____8_4f_100b3c00,s_Drag_Angle_100b3c3c,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xd8) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(char *)(param_1 + 0xe8) == '\0') {
    _DrawDebugString__6WindowFPc(param_2,s_Not_Dragging_100b3c50);
  }
  else {
    _DrawDebugString__6WindowFPc(param_2,s_Dragging_100b3c47);
  }
  if (*(int *)(param_1 + 0xe0) != 0) {
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200(*(int *)(param_1 + 0xe0),param_2);
  }
  return;
}


// ==== .zPossibleTarget__16UIGroundLocationFP5Thing @ 10074100 ====

void .debug::_zPossibleTarget__16UIGroundLocationFP5Thing(void)

{
  return;
}


// ==== .SetSelector__16UIGroundLocationFP5Thing @ 10074150 ====

void .debug::_SetSelector__16UIGroundLocationFP5Thing(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0xe4) = param_2;
  return;
}


// ==== .StartDrag__16UIGroundLocationFv @ 100741a0 ====

undefined1 .debug::_StartDrag__16UIGroundLocationFv(int param_1)

{
  if (*(int *)(param_1 + 0xe0) == 0) {
    *(undefined1 *)(param_1 + 0xe8) = 0;
  }
  else {
    *(undefined1 *)(param_1 + 0xe8) = 1;
    *(undefined4 *)(param_1 + 0xc0) = *(undefined4 *)(param_1 + 0xb4);
    *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(param_1 + 0xb8);
    *(undefined4 *)(param_1 + 200) = *(undefined4 *)(param_1 + 0xbc);
    *(undefined4 *)(param_1 + 0xec) = 0;
  }
  return *(undefined1 *)(param_1 + 0xe8);
}


// ==== .EndDrag__16UIGroundLocationFUc @ 10074220 ====

void .debug::_EndDrag__16UIGroundLocationFUc(void)

{
  _DebugBreak();
  return;
}


// ==== .ForceTarget__16UIGroundLocationFP5Thing @ 10074280 ====

void .debug::_ForceTarget__16UIGroundLocationFP5Thing(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0xe0) = param_2;
  return;
}


// ==== .IsMouseDown__16UIGroundLocationFv @ 100742d0 ====

undefined1 .debug::_IsMouseDown__16UIGroundLocationFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0xe8);
}


// ==== .IsMouseVisible__16UIGroundLocationFv @ 10074310 ====

undefined1 .debug::_IsMouseVisible__16UIGroundLocationFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0xe9);
}
