// ==== .__ct__18Striker4ControllerFv @ 1006d0a0 ====

undefined4 * .debug::___ct__18Striker4ControllerFv(undefined4 *param_1)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab2c4;
  ppuVar4 = &_toc;
  ___ct__23AttackerRobotControllerFv();
  fVar1 = *(float *)puVar3;
  *param_1 = ppuVar4 + 0x3c8;
  fVar2 = *(float *)(puVar3 + 4);
  *(undefined4 *)((int)param_1 + 0x19a) = 0;
  *(float *)((int)param_1 + 0x192) = fVar1 * DAT_100b774c;
  *(float *)((int)param_1 + 0x196) = fVar2 * DAT_100b774c;
  return param_1;
}


// ==== .__dt__18Striker4ControllerFv @ 1006d150 ====

undefined4 * .debug::___dt__18Striker4ControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b32f0;
    ___dt__23AttackerRobotControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__18Striker4ControllerFP9WorldItem @ 1006d1f0 ====

longlong .debug::_MakeObject__18Striker4ControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x19e);
  if (lVar1 != 0) {
    ___ct__18Striker4ControllerFv();
  }
  return lVar1;
}


// ==== .CheckFiring__18Striker4ControllerFv @ 1006d270 ====

void .debug::_CheckFiring__18Striker4ControllerFv(int param_1)

{
  longlong lVar1;
  undefined **ppuVar2;
  
  ppuVar2 = &_toc;
  lVar1 = (ulonglong)*(uint *)(param_1 + 0x19a) - (ulonglong)DAT_100b8a5c;
  *(int *)(param_1 + 0x19a) = (int)lVar1;
  if (lVar1 < 1) {
    if ((*(short *)(param_1 + 0x168) + 5 < (int)*(short *)(param_1 + 0xd2)) &&
       (*(float *)(param_1 + 0x11a) <= *(float *)(param_1 + 0x192))) {
      _FireCannon__18Striker4ControllerFv();
      if (ppuVar2[0x14fd] == (undefined *)0x0) {
        return;
      }
      _SendFireCannon__12GridzNetGameFs(ppuVar2[0x14fd],*(undefined2 *)(param_1 + 6));
      return;
    }
    *(undefined4 *)(param_1 + 0x19a) = 0;
  }
  return;
}


// ==== .AddObstacleThing__18Striker4ControllerFP5Thing @ 1006d340 ====

void .debug::_AddObstacleThing__18Striker4ControllerFP5Thing(int param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  undefined8 uVar3;
  double dVar4;
  
  sVar1 = _GetOwner__11PieceSpriteFv(param_2);
  sVar2 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  if (sVar1 == sVar2) {
    sVar1 = -0x19;
    goto LAB_1006d410;
  }
  sVar1 = _GetType__5ThingFv(param_2);
  if (sVar1 < 0x32) {
    if (sVar1 < 0x2d) {
      if (sVar1 < 0x28) goto LAB_1006d3f8;
      sVar1 = (sVar1 + -0x27) * 10;
    }
    else {
      sVar1 = (sVar1 + -0x2c) * 0x14;
    }
  }
  else if (sVar1 < 0x37) {
    sVar1 = (sVar1 + -0x31) * 0x28;
  }
  else {
LAB_1006d3f8:
    sVar1 = 0;
  }
  if (0 < sVar1) {
    sVar1 = sVar1 + 0x14;
  }
LAB_1006d410:
  if (sVar1 != 0) {
    uVar3 = _AngleToTarget__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    dVar4 = (double)_GetDistanceTo__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    _AddObstacle__21RobotWorkerControllerFffs((double)(float)dVar4,uVar3,param_1);
  }
  return;
}


// ==== .DoNormalMove__18Striker4ControllerFv @ 1006d4c0 ====

void .debug::_DoNormalMove__18Striker4ControllerFv(int param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  char cVar3;
  double dVar4;
  undefined1 auStack_30 [12];
  undefined1 local_24 [36];
  
  puVar1 = PTR_DAT_100ab2c4;
  ppuVar2 = &_toc;
  if (*(int *)(param_1 + 0xc) != 0) {
    dVar4 = (double)*(float *)(PTR_DAT_100ab2c4 + 8);
    _ImpetusTo__5ThingFfffUc(dVar4,dVar4,dVar4);
    cVar3 = _IsPinned__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
    if (cVar3 == '\0') {
      *(undefined4 *)(param_1 + 0xb8) = 900;
      _CheckTarget__21RobotWorkerControllerFv(param_1);
      _CheckFiring__18Striker4ControllerFv(param_1);
      if (*(int *)(param_1 + 0x7e) == 0) {
        cVar3 = _ComputeTargetPosition__23AttackerRobotControllerFP5RwV3d(param_1,auStack_30);
        if (cVar3 == '\0') {
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
          cVar3 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc));
          if (cVar3 == '\0') {
            if (*(int *)(param_1 + 0x158) == 0x869) {
              cVar3 = _HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df
                                ((double)*(float *)(puVar1 + 0xc),param_1,
                                 *(undefined4 *)(param_1 + 0xc),local_24);
              if (cVar3 != '\0') {
                *(bool *)(param_1 + 0x18c) = *(char *)(param_1 + 0x18c) == '\0';
              }
            }
            else if (*(int *)(param_1 + 0x158) == 0x86c) {
              _HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df
                        ((double)*(float *)(puVar1 + 0x10),param_1,*(undefined4 *)(param_1 + 0xc),
                         param_1 + 0x15c);
            }
            else {
              _DoRandomMove__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc))
              ;
            }
          }
        }
        else {
          _HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df
                    ((double)(float)ppuVar2[0x14df],param_1,*(undefined4 *)(param_1 + 0xc),
                     auStack_30);
        }
      }
      else {
        _HomeIn__21RobotWorkerControllerFP5Thingf
                  ((double)*(float *)(param_1 + 0x196),param_1,*(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  return;
}


// ==== .FireCannon__18Striker4ControllerFv @ 1006d6c0 ====

void .debug::_FireCannon__18Striker4ControllerFv(int param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  _FireObject__12BulletSpriteFP5Thingfffs
            ((double)*(float *)(PTR_DAT_100ab2c4 + 8),(double)*(float *)PTR_DAT_100ab2c4,
             (double)*(float *)(PTR_DAT_100ab2c4 + 0x14),*(undefined4 *)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0x19a) = 0x78;
  if (ppuVar1[0x14d5] != (undefined *)0x0) {
    _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
              (ppuVar1[0x14d5],0x698b,*(undefined4 *)(param_1 + 0xc));
  }
  return;
}
