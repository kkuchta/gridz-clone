// ==== .__ct__17Hacker5ControllerFv @ 10072e80 ====

undefined4 * .debug::___ct__17Hacker5ControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__22RobotBreakerControllerFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c27];
  *param_1 = ppuVar3 + 0x5ba;
  uVar1 = *puVar2;
  param_1[0x5e] = 0;
  *(undefined1 *)(param_1 + 0x5f) = 0;
  *(undefined4 *)((int)param_1 + 0x17e) = 0xffffffff;
  param_1[0x5d] = uVar1;
  return param_1;
}


// ==== .__dt__17Hacker5ControllerFv @ 10072f10 ====

undefined4 * .debug::___dt__17Hacker5ControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3ab8;
    ___dt__22RobotBreakerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__17Hacker5ControllerFP9WorldItem @ 10072fb0 ====

ulonglong .debug::_MakeObject__17Hacker5ControllerFP9WorldItem(void)

{
  ulonglong uVar1;
  
  uVar1 = FUN_1009c350(0x182);
  if (uVar1 != 0) {
    ___ct__17Hacker5ControllerFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
    _MakeFlailBall__17Hacker5ControllerFv(uVar1);
  }
  return uVar1;
}


// ==== .PrivateChange__17Hacker5ControllerFP5Thing @ 10073050 ====

undefined8 .debug::_PrivateChange__17Hacker5ControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  longlong lVar2;
  undefined **ppuVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  short sVar7;
  double in_f31;
  undefined **local_4c;
  
  puVar1 = PTR_DAT_100ab334;
  ppuVar3 = &_toc;
  if (*(int *)(param_1 + 0xc) != 0) {
    ppuVar3 = &_toc;
    _RotateBlades__16FlailPieceSpriteFf((double)*(float *)(PTR_DAT_100ab334 + 4));
    in_f31 = (double)_RotateFlail__16FlailPieceSpriteFf
                               ((double)*(float *)(puVar1 + 8),*(undefined4 *)(param_1 + 0xc));
  }
  uVar4 = _PrivateChange__21RobotWorkerControllerFP5Thing(param_1,param_2);
  if ((*(int *)(param_1 + 0x178) != 0) && (*(int *)(param_1 + 0xc) != 0)) {
    _MoveTo__5ThingFP5Thing(*(int *)(param_1 + 0x178));
    _AddAngle((double)*(float *)(puVar1 + 0xc),-in_f31);
    _RotateToY__5ThingFf(*(undefined4 *)(param_1 + 0x178));
    _MoveBy__5ThingFfffUc
              ((double)*(float *)(puVar1 + 0x10),(double)*(float *)(puVar1 + 0x14),
               (double)*(float *)(puVar1 + 0x18),*(undefined4 *)(param_1 + 0x178));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0x178));
    if (*(char *)(param_1 + 0x17c) == '\0') {
      uVar5 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
      uVar6 = _GetWeapons__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x178),uVar5);
      ppuVar3 = local_4c;
      _SetWeapons__11PieceSpriteFs(*(undefined4 *)(param_1 + 0x178),uVar6);
    }
    if (*(uint *)(param_1 + 0x17e) == 0xffffffff) {
      sVar7 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0x178));
      if (sVar7 != 0x24) {
        *(undefined4 *)(param_1 + 0x17e) = 0x2d;
      }
    }
    else {
      lVar2 = (ulonglong)*(uint *)(param_1 + 0x17e) - ZEXT48(ppuVar3[0x19a3]);
      *(int *)(param_1 + 0x17e) = (int)lVar2;
      if (lVar2 < 1) {
        *(undefined4 *)(param_1 + 0x17e) = 0xffffffff;
        _SetType__5ThingFs(*(undefined4 *)(param_1 + 0x178),0x24);
      }
    }
  }
  return uVar4;
}


// ==== .MakeFlailBall__17Hacker5ControllerFv @ 10073250 ====

void .debug::_MakeFlailBall__17Hacker5ControllerFv(int param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  double dVar3;
  undefined1 auStack_30 [4];
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  puVar1 = PTR_DAT_100ab334;
  uVar2 = _GetMaker__4GameFv(DAT_100b7720);
  dVar3 = (double)*(float *)(puVar1 + 0x10);
  _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
            (dVar3,dVar3,dVar3,uVar2,param_1 + 0x178,auStack_30,0x9f,6);
  if (*(int *)(param_1 + 0x178) != 0) {
    _SetVector((double)*(float *)(puVar1 + 0x1c),(double)*(float *)(puVar1 + 0x14),
               (double)*(float *)(puVar1 + 0x1c),&local_2c);
    _SetVector((double)*(float *)(puVar1 + 0x1c),(double)*(float *)(puVar1 + 0x14),
               (double)*(float *)(puVar1 + 0x1c),&local_20);
    _SetBLLnFUROffsets__5ThingF5RwV3d5RwV3d
              (*(undefined4 *)(param_1 + 0x178),local_2c,local_28,local_24,local_20,local_1c,
               local_18);
    _SetAlwaysChanges__5ThingFUc(*(undefined4 *)(param_1 + 0x178),1);
    _SetType__5ThingFs(*(undefined4 *)(param_1 + 0x178),0x24);
  }
  return;
}


// ==== .DoNormalMove__17Hacker5ControllerFv @ 10073380 ====

void .debug::_DoNormalMove__17Hacker5ControllerFv(undefined8 param_1)

{
  _DoNormalMove__22RobotBreakerControllerFv();
  _CheckFlight__17Hacker5ControllerFv(param_1);
  return;
}


// ==== .CheckFlight__17Hacker5ControllerFv @ 10073400 ====

void .debug::_CheckFlight__17Hacker5ControllerFv(int param_1)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  float local_30;
  float local_2c;
  float local_28;
  
  puVar3 = PTR_DAT_100ab334;
  ppuVar4 = &_toc;
  _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),&local_30);
  if (*(int *)(param_1 + 0x7e) == 0) {
    fVar2 = *(float *)(puVar3 + 0x24) *
            (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)ppuVar4[-0x1c29]);
  }
  else {
    fVar2 = *(float *)(puVar3 + 0x20) *
            (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)ppuVar4[-0x1c29]);
  }
  fVar1 = *(float *)(puVar3 + 0x10);
  if (fVar1 != fVar2) {
    local_2c = local_2c + fVar2;
    if (fVar1 <= local_2c) {
      if (*(float *)(puVar3 + 0x28) < local_2c) {
        local_2c = *(float *)(puVar3 + 0x28);
      }
    }
    else {
      local_2c = fVar1;
    }
    _MoveTo__5ThingFfff((double)local_30,(double)local_2c,(double)local_28,
                        *(undefined4 *)(param_1 + 0xc));
  }
  return;
}
