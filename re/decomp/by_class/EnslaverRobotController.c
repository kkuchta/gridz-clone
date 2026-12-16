// ==== .__ct__23EnslaverRobotControllerFv @ 1006c490 ====

undefined4 * .debug::___ct__23EnslaverRobotControllerFv(undefined4 *param_1)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab2bc;
  ppuVar4 = &_toc;
  ___ct__23AttackerRobotControllerFv();
  fVar1 = *(float *)puVar3;
  *param_1 = ppuVar4 + 0x382;
  fVar2 = *(float *)(puVar3 + 4);
  *(undefined2 *)(param_1 + 1) = 0x18;
  *(undefined4 *)((int)param_1 + 0x192) = 0;
  *(undefined4 *)((int)param_1 + 0x19e) = 0;
  *(float *)((int)param_1 + 0x196) = fVar1 * DAT_100b774c;
  *(float *)((int)param_1 + 0x19a) = fVar2 * DAT_100b774c;
  return param_1;
}


// ==== .__dt__23EnslaverRobotControllerFv @ 1006c550 ====

undefined4 * .debug::___dt__23EnslaverRobotControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b31d8;
    ___dt__23AttackerRobotControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__23EnslaverRobotControllerFP9WorldItem @ 1006c5f0 ====

longlong .debug::_MakeObject__23EnslaverRobotControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x1a2);
  if (lVar1 != 0) {
    ___ct__23EnslaverRobotControllerFv();
  }
  return lVar1;
}


// ==== .SetWhip__23EnslaverRobotControllerFP13ArmController @ 1006c680 ====

void .debug::_SetWhip__23EnslaverRobotControllerFP13ArmController(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x192) = param_2;
  return;
}


// ==== .DoNormalMove__23EnslaverRobotControllerFv @ 1006c6d0 ====

void .debug::_DoNormalMove__23EnslaverRobotControllerFv(int param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  char cVar3;
  double dVar4;
  undefined1 auStack_30 [12];
  undefined1 local_24 [36];
  
  puVar1 = PTR_DAT_100ab2bc;
  ppuVar2 = &_toc;
  if (*(int *)(param_1 + 0xc) != 0) {
    dVar4 = (double)*(float *)(PTR_DAT_100ab2bc + 8);
    _ImpetusTo__5ThingFfffUc(dVar4,dVar4,dVar4);
    cVar3 = _IsPinned__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
    if (cVar3 == '\0') {
      *(undefined4 *)(param_1 + 0xb8) = 900;
      _CheckTarget__21RobotWorkerControllerFv(param_1);
      _CheckWhipping__23EnslaverRobotControllerFv(param_1);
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
                  ((double)*(float *)(param_1 + 0x19a),param_1,*(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  return;
}


// ==== .CheckWhipping__23EnslaverRobotControllerFv @ 1006c8d0 ====

void .debug::_CheckWhipping__23EnslaverRobotControllerFv(int param_1)

{
  longlong lVar1;
  undefined **ppuVar2;
  
  ppuVar2 = &_toc;
  lVar1 = (ulonglong)*(uint *)(param_1 + 0x19e) - (ulonglong)DAT_100b8a5c;
  *(int *)(param_1 + 0x19e) = (int)lVar1;
  if (lVar1 < 1) {
    if ((0 < *(short *)(param_1 + 0xd2)) &&
       (*(float *)(param_1 + 0x11a) <= *(float *)(param_1 + 0x196))) {
      _StartWhip__23EnslaverRobotControllerFv();
      *(undefined4 *)(param_1 + 0x19e) = 0x3c;
      if (ppuVar2[0x14fd] == (undefined *)0x0) {
        return;
      }
      _SendStartWhip__12GridzNetGameFs(ppuVar2[0x14fd],*(undefined2 *)(param_1 + 6));
      return;
    }
    *(undefined4 *)(param_1 + 0x19e) = 0;
  }
  return;
}


// ==== .StartWhip__23EnslaverRobotControllerFv @ 1006c9b0 ====

void .debug::_StartWhip__23EnslaverRobotControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0x192) != 0) {
    _StartWhip__13ArmControllerFv();
  }
  return;
}
