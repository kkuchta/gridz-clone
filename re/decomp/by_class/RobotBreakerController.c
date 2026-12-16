// ==== .__ct__22RobotBreakerControllerFv @ 10072080 ====

undefined4 * .debug::___ct__22RobotBreakerControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__21RobotWorkerControllerFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c2b];
  *param_1 = ppuVar3 + 0x572;
  uVar1 = *puVar2;
  *(undefined2 *)(param_1 + 0x5a) = 100;
  *(undefined2 *)((int)param_1 + 0x172) = 0;
  param_1[0x5d] = uVar1;
  return param_1;
}


// ==== .__dt__22RobotBreakerControllerFv @ 10072110 ====

undefined4 * .debug::___dt__22RobotBreakerControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3998;
    ___dt__21RobotWorkerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DoNormalMove__22RobotBreakerControllerFv @ 100721b0 ====

void .debug::_DoNormalMove__22RobotBreakerControllerFv(int param_1)

{
  char cVar1;
  
  *(undefined4 *)(param_1 + 0xb8) = 900;
  if (DAT_100b8abc != 0) {
    _CheckTarget__21RobotWorkerControllerFv();
    if (*(int *)(param_1 + 0x7e) != 0) {
      _IsTargetDirectionSafe__22RobotBreakerControllerFv(param_1);
    }
    if (*(int *)(param_1 + 0x7e) == 0) {
      cVar1 = _IsPinned__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
      if ((cVar1 == '\0') &&
         (cVar1 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc)), cVar1 == '\0')) {
        _DoRandomMove__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
      }
    }
    else {
      *(undefined2 *)(param_1 + 0xae) = 300;
      cVar1 = _HomeIn__21RobotWorkerControllerFP5Thingf
                        ((double)*(float *)(param_1 + 0x174),param_1,*(undefined4 *)(param_1 + 0xc))
      ;
      if (cVar1 != '\0') {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x839);
        _NetCheckState__21RobotWorkerControllerFs(param_1,0x839);
      }
    }
  }
  return;
}


// ==== .MakeObject__22RobotBreakerControllerFP9WorldItem @ 100722f0 ====

longlong .debug::_MakeObject__22RobotBreakerControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x178);
  if (lVar1 != 0) {
    ___ct__22RobotBreakerControllerFv();
  }
  return lVar1;
}


// ==== .DoMethod__22RobotBreakerControllerFUlUl @ 10072380 ====

void .debug::_DoMethod__22RobotBreakerControllerFUlUl(int param_1,int param_2,undefined2 param_3)

{
  if (param_2 == 0x7e5) {
    *(undefined2 *)(param_1 + 0x172) = param_3;
  }
  else if ((param_2 < 0x7e5) && (0x7e3 < param_2)) {
    if (DAT_100b77c4 == 0) {
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
      FUN_100a3200();
    }
    else {
      _DoNetHitPost__22RobotBreakerControllerFP12GridzNetGame();
    }
  }
  else {
    _DoMethod__21RobotWorkerControllerFUlUl();
  }
  return;
}


// ==== .DoHitPost__22RobotBreakerControllerFv @ 10072430 ====

void .debug::_DoHitPost__22RobotBreakerControllerFv(int param_1)

{
  undefined4 uVar1;
  short sVar5;
  char cVar6;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar4;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_2c [44];
  
  uVar1 = DAT_100b7720;
  _CheckTarget__21RobotWorkerControllerFv();
  iVar4 = *(int *)(param_1 + 0x7e);
  if (iVar4 == 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83a);
  }
  else {
    sVar5 = _GetWeapons__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
    cVar6 = FUN_100a3200(iVar4,-sVar5);
    uVar2 = _GetOwner__11PieceSpriteFv(iVar4);
    _PostAffected__13PowerGridGameFsP5ThingP5Thing(uVar1,uVar2,iVar4,*(undefined4 *)(param_1 + 0xc))
    ;
    uVar3 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    _PostAffected2__13PowerGridGameFsP5Things(uVar1,uVar2,iVar4,uVar3);
    _GetPosition__5ThingFP5RwV3d(iVar4,auStack_2c);
    _World2Tile(auStack_2c,&local_30,&local_2e);
    if (cVar6 == '\0') {
      if (DAT_100b8abc != 0) {
        _DamagePost__5BoardFss(DAT_100b8abc,local_30,local_2e);
      }
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(iVar4,0x7d3);
    }
    else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(iVar4,0x83a);
      if (DAT_100b8abc != 0) {
        _DestroyPost__5BoardFssUc(DAT_100b8abc,local_30,local_2e,1);
      }
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83a);
      sVar5 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
      if ((1 < sVar5) && (iVar4 = _GetPlayer__13PowerGridGameFs(uVar1), iVar4 != 0)) {
        uVar3 = _GetController__5ThingFv();
        _PostSpotAvailable__15AIPGController4Fss(uVar3,local_30,local_2e);
      }
    }
    if ((short)uVar2 == 1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x698d);
    }
    else {
      _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
                (DAT_100b7724,0x6989,*(undefined4 *)(param_1 + 0xc));
    }
  }
  return;
}


// ==== .ScanBoard__22RobotBreakerControllerFv @ 10072690 ====

void .debug::_ScanBoard__22RobotBreakerControllerFv(void)

{
  short sVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  int iVar4;
  char cVar5;
  double in_f28;
  double in_f29;
  double in_f30;
  double in_f31;
  
  ppuVar3 = &_toc;
  iVar4 = FUN_1009c618();
  puVar2 = ppuVar3[-0x1c2b];
  sVar1 = *(short *)(iVar4 + 0x172);
  if (sVar1 == 0x872) {
    in_f28 = (double)*(float *)(puVar2 + 8);
    in_f29 = (double)*(float *)(puVar2 + 0x10);
    in_f30 = (double)*(float *)(puVar2 + 0xc);
    in_f31 = in_f28;
  }
  else if (sVar1 < 0x872) {
    if (0x870 < sVar1) {
      in_f29 = (double)*(float *)(puVar2 + 0xc);
      in_f28 = (double)*(float *)(puVar2 + 0x10);
      in_f30 = in_f29;
      in_f31 = (double)*(float *)(puVar2 + 0x14);
    }
  }
  else if (sVar1 < 0x874) {
    in_f30 = (double)*(float *)(puVar2 + 0xc);
    in_f28 = (double)*(float *)(puVar2 + 4);
    in_f29 = (double)*(float *)(puVar2 + 8);
    in_f31 = in_f30;
  }
  cVar5 = _ArePostsTimed__5BoardFv();
  if (cVar5 != '\0') {
    in_f28 = (double)(float)(in_f28 * (double)*(float *)(puVar2 + 0x18));
  }
  _ScanBoardHacker__5BoardFP5Thingffff
            (in_f28,in_f29,in_f30,in_f31,ppuVar3[0x19bb],*(undefined4 *)(iVar4 + 0xc));
  FUN_1009c668();
  return;
}


// ==== .AddObstacleThing__22RobotBreakerControllerFP5Thing @ 100727a0 ====

void .debug::_AddObstacleThing__22RobotBreakerControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  short sVar2;
  short sVar3;
  undefined8 uVar4;
  double dVar5;
  undefined8 uVar6;
  
  puVar1 = PTR_DAT_100ab324;
  sVar2 = _GetOwner__11PieceSpriteFv(param_2);
  sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  if (sVar2 == sVar3) {
    sVar2 = -0x19;
    goto LAB_10072870;
  }
  sVar2 = _GetType__5ThingFv(param_2);
  if (sVar2 < 0x32) {
    if (0x2c < sVar2) {
      sVar2 = (sVar2 + -0x2c) * -0x28;
      goto LAB_10072870;
    }
    if (0x27 < sVar2) {
      sVar2 = (sVar2 + -0x27) * -10;
      goto LAB_10072870;
    }
  }
  else if (sVar2 < 0x37) {
    sVar2 = (sVar2 + -0x31) * -10;
    goto LAB_10072870;
  }
  sVar2 = 0;
LAB_10072870:
  if (sVar2 != 0) {
    uVar4 = _AngleToTarget__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    dVar5 = (double)_GetDistanceTo__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    dVar5 = (double)(float)dVar5;
    _AddObstacle__21RobotWorkerControllerFffs(dVar5,uVar4,param_1);
    uVar6 = _AddAngle(uVar4,(double)*(float *)(puVar1 + 0x1c));
    _AddObstacle__21RobotWorkerControllerFffs(dVar5,uVar6,param_1);
    uVar4 = _AddAngle(uVar4,(double)*(float *)(puVar1 + 0x20));
    _AddObstacle__21RobotWorkerControllerFffs(dVar5,uVar4,param_1);
  }
  return;
}


// ==== .IsTargetDirectionSafe__22RobotBreakerControllerFv @ 10072990 ====

bool .debug::_IsTargetDirectionSafe__22RobotBreakerControllerFv(int param_1)

{
  char cVar1;
  double dVar2;
  undefined8 uVar3;
  
  dVar2 = (double)_GetDistanceTo__5ThingFP5Thing
                            (*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x7e));
  dVar2 = (double)(float)dVar2;
  uVar3 = _AngleToTarget__5ThingFP5Thing
                    (*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x7e));
  cVar1 = _IsDirectionSafe__21RobotWorkerControllerFff(dVar2,uVar3,param_1);
  if (cVar1 == '\0') {
    *(undefined4 *)(param_1 + 0x7e) = 0;
    _CheckState__10ControllerFs(param_1,0x83a);
  }
  return cVar1 != '\0';
}


// ==== .DoNetHitPost__22RobotBreakerControllerFP12GridzNetGame @ 10072a80 ====

void .debug::_DoNetHitPost__22RobotBreakerControllerFP12GridzNetGame(int param_1,undefined8 param_2)

{
  short sVar3;
  undefined8 uVar1;
  undefined8 uVar2;
  
  sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  if (sVar3 == 1) {
    _CheckTarget__21RobotWorkerControllerFv(param_1);
    if (*(int *)(param_1 + 0x7e) == 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83a);
    }
    else {
      uVar1 = _GetObjectID__9GDCObjectFv();
      uVar2 = _GetWeapons__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
      _SendHitPostMessage__12GridzNetGameFss(param_2,uVar1,uVar2);
    }
  }
  return;
}
