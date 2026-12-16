// ==== .__ct__18UIXhairsControllerFv @ 10079250 ====

undefined4 * .debug::___ct__18UIXhairsControllerFv(undefined4 *param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  undefined4 uVar3;
  
  puVar1 = PTR_DAT_100ab388;
  ppuVar2 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar2 + 0x702;
  *(undefined2 *)(param_1 + 1) = 0x50;
  uVar3 = _GetScene__4GameFv(ppuVar2[0x14d4]);
  *(undefined4 *)((int)param_1 + 0xa6) = uVar3;
  uVar3 = *(undefined4 *)puVar1;
  *(undefined2 *)((int)param_1 + 0xaa) = 0;
  param_1[0x2b] = uVar3;
  param_1[0x2c] = uVar3;
  return param_1;
}


// ==== .__dt__18UIXhairsControllerFv @ 10079300 ====

undefined4 * .debug::___dt__18UIXhairsControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3fd8;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__18UIXhairsControllerFP5Thing @ 100793a0 ====

undefined8 .debug::_PrivateChange__18UIXhairsControllerFP5Thing(int param_1)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  ulonglong uVar5;
  double dVar6;
  undefined1 local_50 [4];
  short local_4c;
  short local_4a;
  undefined1 auStack_48 [12];
  undefined1 auStack_3c [12];
  float local_30 [2];
  float local_28;
  
  puVar3 = PTR_DAT_100ab388;
  ppuVar4 = &_toc;
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) != 0) {
    _GetCurrentMouseLoc__4GameFv(&local_4c,DAT_100b7720);
    uVar5 = _IsPointInView__9HalfSceneFP5Point(*(undefined4 *)(param_1 + 0xa6),local_50);
    _SetVisible__5ThingFUc(*(undefined4 *)(param_1 + 0xc),uVar5);
    if ((uVar5 & 0xff) != 0) {
      _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,(int)local_4a ^ 0x80000000) -
                                         *(double *)ppuVar4[-0x1c13]),
                          (double)(float)((double)CONCAT44(0x43300000,(int)local_4c ^ 0x80000000) -
                                         *(double *)ppuVar4[-0x1c13]),(double)*(float *)(puVar3 + 4)
                          ,*(undefined4 *)(param_1 + 0xc));
      uVar5 = _GetCurrentThing__4GameFv(DAT_100b7720);
      if ((uVar5 & 0xffffffff) == 0) {
        *(undefined2 *)(param_1 + 0xaa) = 0;
      }
      else {
        _GetPosition__5ThingFP5RwV3d(uVar5,auStack_48);
        _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x7e),auStack_3c);
        _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_48,auStack_3c,local_30);
        dVar6 = (double)_VectorMagnitude__FP5RwV3d(local_30);
        fVar1 = *(float *)puVar3;
        *(float *)(param_1 + 0xac) = (float)dVar6;
        *(undefined2 *)(param_1 + 0xaa) = 1;
        if (fVar1 == local_28) {
          *(float *)(param_1 + 0xb0) = fVar1;
        }
        else {
          dVar6 = .glue::atan((double)(local_30[0] / local_28));
          fVar1 = *(float *)(puVar3 + 8);
          fVar2 = *(float *)puVar3;
          *(float *)(param_1 + 0xb0) = (float)dVar6 * fVar1;
          dVar6 = (double)_AddAngle((double)((float)dVar6 * fVar1),(double)fVar2);
          *(float *)(param_1 + 0xb0) = (float)dVar6;
          if (*(float *)puVar3 < local_28) {
            dVar6 = (double)_AddAngle((double)*(float *)(param_1 + 0xb0),
                                      (double)*(float *)(puVar3 + 0xc));
            *(float *)(param_1 + 0xb0) = (float)dVar6;
          }
        }
      }
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xc),*(undefined2 *)(param_1 + 0xaa),0x24);
    }
  }
  return 0;
}


// ==== .DrawDebugInfo__18UIXhairsControllerFP6Window @ 100795d0 ====

void .debug::_DrawDebugInfo__18UIXhairsControllerFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Cross_Hairs_Controller_Info__100b4028);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xb0) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4045,s_Target_Angle_100b4051,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xb0) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}
