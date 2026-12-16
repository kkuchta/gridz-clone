// ==== .__ct__18Builder3ControllerFv @ 100684c0 ====

undefined4 * .debug::___ct__18Builder3ControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__21RobotWorkerControllerFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c51];
  *param_1 = ppuVar3 + 0x247;
  uVar1 = *puVar2;
  *(undefined1 *)((int)param_1 + 0x172) = 1;
  param_1[0x5d] = 0;
  *(undefined4 *)((int)param_1 + 0xce) = uVar1;
  return param_1;
}


// ==== .__dt__18Builder3ControllerFv @ 10068550 ====

undefined4 * .debug::___dt__18Builder3ControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2cec;
    ___dt__21RobotWorkerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__18Builder3ControllerFP9WorldItem @ 100685f0 ====

longlong .debug::_MakeObject__18Builder3ControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x178);
  if (lVar1 != 0) {
    ___ct__18Builder3ControllerFv();
  }
  return lVar1;
}


// ==== .TurnToBestDirection__18Builder3ControllerFP5Thing @ 10068670 ====

void .debug::_TurnToBestDirection__18Builder3ControllerFP5Thing(int param_1)

{
  bool bVar1;
  longlong lVar2;
  char cVar3;
  
  lVar2 = (ulonglong)*(uint *)(param_1 + 0x174) - (ulonglong)DAT_100b8a5c;
  bVar1 = lVar2 < 1;
  *(int *)(param_1 + 0x174) = (int)lVar2;
  if (bVar1) {
    *(undefined4 *)(param_1 + 0x174) = 0x3c;
  }
  if (*(char *)(param_1 + 0x172) == '\0') {
    cVar3 = _ReverseToBestDirection__18Builder3ControllerFP5Thing(param_1);
    if ((cVar3 == '\0') && (bVar1)) {
      *(undefined1 *)(param_1 + 0x172) = 1;
    }
  }
  else {
    cVar3 = _ForwardToBestDirection__18Builder3ControllerFP5Thing(param_1);
    if ((cVar3 == '\0') && (bVar1)) {
      *(undefined1 *)(param_1 + 0x172) = 0;
    }
  }
  return;
}


// ==== .ReverseToBestDirection__18Builder3ControllerFP5Thing @ 10068770 ====

ulonglong .debug::_ReverseToBestDirection__18Builder3ControllerFP5Thing
                    (int param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  undefined *puVar3;
  char cVar4;
  ulonglong uVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  double dVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  double in_f29;
  double dVar12;
  double dVar13;
  
  puVar3 = PTR_DAT_100ab28c;
  uVar5 = 0;
  dVar13 = (double)DAT_100b7748;
  if (0x13 < *(short *)(param_1 + 0xde)) {
    if ((double)*(float *)(param_1 + 0x132) < (double)*(float *)(param_1 + 0x102)) {
      if ((double)*(float *)(param_1 + 0x132) <= dVar13) {
        uVar5 = 1;
      }
      else {
        uVar5 = _IsDirectionClear__21RobotWorkerControllerFff
                          (dVar13,(double)*(float *)(PTR_DAT_100ab28c + 4));
      }
      if ((uVar5 & 0xff) != 0) {
        _ComputeMoveDistance__21RobotWorkerControllerFf((double)*(float *)puVar3,param_1);
        _MoveByZ__5ThingFfUc(param_2);
      }
    }
  }
  if ((uVar5 & 0xff) == 0) {
    dVar12 = (double)*(float *)(puVar3 + 8);
    iVar7 = param_1 + 10;
    iVar8 = param_1 + 0x14;
    sVar6 = 5;
    while (((uVar5 & 0xff) == 0 && (3 < sVar6))) {
      if (0x13 < *(short *)(iVar7 + 0xd2)) {
        if ((double)*(float *)(iVar8 + 0x11a) <= (double)*(float *)(iVar8 + 0xea)) {
          if ((double)*(float *)(iVar8 + 0x11a) <= dVar13) {
            uVar5 = 1;
            in_f29 = dVar12;
          }
          else {
            uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar13,dVar12,param_1);
            in_f29 = dVar12;
          }
          dVar12 = in_f29;
        }
      }
      sVar1 = *(short *)(param_1 + (int)(((longlong)(short)(0xc - sVar6) & 0xffffffffU) << 1) + 0xd2
                        );
      if (0x13 < sVar1) {
        iVar2 = param_1 + (int)(((longlong)(short)(0xc - sVar6) & 0xffffffffU) << 2);
        dVar9 = (double)*(float *)(iVar2 + 0x11a);
        if (dVar9 <= (double)*(float *)(iVar2 + 0xea)) {
          if ((uVar5 & 0xff) == 0) {
            if (dVar9 <= dVar13) {
              uVar5 = 1;
            }
            else {
              uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar13,-dVar12,param_1);
            }
            in_f29 = -dVar12;
          }
          else if (*(short *)(iVar7 + 0xd2) < sVar1) {
            if (dVar9 <= dVar13) {
              uVar5 = 1;
            }
            else {
              uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar13,-dVar12,param_1);
            }
            in_f29 = -dVar12;
          }
        }
      }
      if ((uVar5 & 0xff) == 0) {
        iVar7 = iVar7 + -2;
        iVar8 = iVar8 + -4;
        sVar6 = sVar6 + -1;
        dVar12 = (double)_AddAngle(dVar12,(double)*(float *)(puVar3 + 0xc));
      }
    }
    if ((uVar5 & 0xff) != 0) {
      dVar13 = (double)_AddAngle((double)*(float *)(puVar3 + 4),-in_f29);
      dVar13 = (double)(float)(dVar13 * (double)*(float *)(puVar3 + 0x10));
      uVar10 = _AddAngle(dVar13,(double)*(float *)(puVar3 + 4));
      uVar11 = _ComputeMoveDistance__21RobotWorkerControllerFf((double)*(float *)puVar3,param_1);
      cVar4 = _IsDirectionClear__21RobotWorkerControllerFff(uVar11,uVar10,param_1);
      if (cVar4 == '\0') {
        if (dVar13 <= (double)*(float *)(puVar3 + 0x14)) {
          *(undefined1 *)(param_1 + 0xcc) = 1;
        }
        else {
          *(undefined1 *)(param_1 + 0xcc) = 0;
        }
        *(undefined1 *)(param_1 + 0xcd) = 1;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(param_2,0x83c);
      }
      else {
        _RotateBy__5ThingFfff
                  ((double)*(float *)(puVar3 + 0x14),-dVar13,(double)*(float *)(puVar3 + 0x14),
                   param_2);
        _MoveByZ__5ThingFfUc(uVar11,param_2);
      }
    }
  }
  return uVar5;
}


// ==== .ForwardToBestDirection__18Builder3ControllerFP5Thing @ 10068aa0 ====

ulonglong .debug::_ForwardToBestDirection__18Builder3ControllerFP5Thing
                    (int param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  undefined *puVar3;
  char cVar4;
  ulonglong uVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  double dVar9;
  double in_f29;
  double dVar10;
  double dVar11;
  
  puVar3 = PTR_DAT_100ab28c;
  uVar5 = 0;
  dVar11 = (double)DAT_100b7748;
  if (0x13 < *(short *)(param_1 + 0xd2)) {
    if ((double)*(float *)(param_1 + 0x11a) < (double)*(float *)(param_1 + 0xea)) {
      if ((double)*(float *)(param_1 + 0x11a) <= dVar11) {
        uVar5 = 1;
      }
      else {
        uVar5 = _IsForwardClear__21RobotWorkerControllerFf(dVar11);
      }
      if ((uVar5 & 0xff) != 0) {
        _ComputeMoveDistance__21RobotWorkerControllerFf((double)*(float *)(puVar3 + 0x18),param_1);
        _MoveByZ__5ThingFfUc(param_2);
      }
    }
  }
  if ((uVar5 & 0xff) == 0) {
    dVar10 = (double)*(float *)(puVar3 + 0x1c);
    iVar7 = param_1 + 2;
    iVar8 = param_1 + 4;
    sVar6 = 1;
    while (((uVar5 & 0xff) == 0 && (sVar6 < 4))) {
      if (0x13 < *(short *)(iVar7 + 0xd2)) {
        if ((double)*(float *)(iVar8 + 0x11a) <= (double)*(float *)(iVar8 + 0xea)) {
          if ((double)*(float *)(iVar8 + 0x11a) <= dVar11) {
            uVar5 = 1;
            in_f29 = dVar10;
          }
          else {
            uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar11,dVar10,param_1);
            in_f29 = dVar10;
          }
          dVar10 = in_f29;
        }
      }
      sVar1 = *(short *)(param_1 + (int)(((longlong)(short)(0xc - sVar6) & 0xffffffffU) << 1) + 0xd2
                        );
      if (0x13 < sVar1) {
        iVar2 = param_1 + (int)(((longlong)(short)(0xc - sVar6) & 0xffffffffU) << 2);
        dVar9 = (double)*(float *)(iVar2 + 0x11a);
        if (dVar9 <= (double)*(float *)(iVar2 + 0xea)) {
          if ((uVar5 & 0xff) == 0) {
            if (dVar9 <= dVar11) {
              uVar5 = 1;
            }
            else {
              uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar11,-dVar10,param_1);
            }
            in_f29 = -dVar10;
          }
          else if (*(short *)(iVar7 + 0xd2) < sVar1) {
            if (dVar9 <= dVar11) {
              uVar5 = 1;
            }
            else {
              uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar11,-dVar10,param_1);
            }
            in_f29 = -dVar10;
          }
        }
      }
      if ((uVar5 & 0xff) == 0) {
        iVar7 = iVar7 + 2;
        iVar8 = iVar8 + 4;
        sVar6 = sVar6 + 1;
        dVar10 = (double)_AddAngle(dVar10,(double)*(float *)(puVar3 + 0x1c));
      }
    }
    if ((uVar5 & 0xff) != 0) {
      dVar10 = (double)(float)(in_f29 * (double)*(float *)(puVar3 + 0x10));
      dVar11 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                                 ((double)*(float *)(puVar3 + 0x18),param_1);
      cVar4 = _IsDirectionClear__21RobotWorkerControllerFff(-dVar11,dVar10,param_1);
      if (cVar4 == '\0') {
        if (dVar10 <= (double)*(float *)(puVar3 + 0x14)) {
          *(undefined1 *)(param_1 + 0xcc) = 1;
        }
        else {
          *(undefined1 *)(param_1 + 0xcc) = 0;
        }
        *(undefined1 *)(param_1 + 0xcd) = 0;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(param_2,0x83c);
      }
      else {
        _RotateBy__5ThingFfff
                  ((double)*(float *)(puVar3 + 0x14),dVar10,(double)*(float *)(puVar3 + 0x14),
                   param_2);
        _MoveByZ__5ThingFfUc(dVar11,param_2);
      }
    }
  }
  return uVar5;
}


// ==== .FindClearDirection__18Builder3ControllerFv @ 10068db0 ====

void .debug::_FindClearDirection__18Builder3ControllerFv(int param_1)

{
  bool bVar1;
  longlong lVar2;
  char cVar3;
  
  lVar2 = (ulonglong)*(uint *)(param_1 + 0x174) - (ulonglong)DAT_100b8a5c;
  bVar1 = lVar2 < 1;
  *(int *)(param_1 + 0x174) = (int)lVar2;
  if (bVar1) {
    *(undefined4 *)(param_1 + 0x174) = 0x3c;
  }
  if (*(char *)(param_1 + 0x172) == '\0') {
                    /* VCALL slot 0x90: ExplodePiece | FindClearBackwardDirection | GetMousePosition
                       | GetShooterID | InitDefaultMap | SetTextTraits */
    cVar3 = FUN_100a3200(param_1);
    if ((cVar3 == '\0') && (bVar1)) {
      *(undefined1 *)(param_1 + 0x172) = 1;
    }
  }
  else {
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
    cVar3 = FUN_100a3200(param_1);
    if ((cVar3 == '\0') && (bVar1)) {
      *(undefined1 *)(param_1 + 0x172) = 0;
    }
  }
  return;
}


// ==== .FindClearForwardDirection__18Builder3ControllerFv @ 10068eb0 ====

longlong .debug::_FindClearForwardDirection__18Builder3ControllerFv(int param_1)

{
  float fVar1;
  undefined *puVar2;
  ulonglong uVar3;
  char cVar5;
  short sVar4;
  short sVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  longlong lVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  
  puVar2 = PTR_DAT_100ab28c;
  uVar3 = ZEXT48(&_toc);
  dVar13 = (double)*(float *)(PTR_DAT_100ab28c + 0x14);
  lVar10 = 0;
  sVar7 = -1;
  sVar4 = 10;
  sVar6 = 0;
  dVar12 = (double)DAT_100b7748;
  dVar11 = dVar13;
  iVar9 = param_1;
  iVar8 = param_1;
  while( true ) {
    if (0xb < sVar6) break;
    if ((sVar6 < 4) || (8 < sVar6)) {
      if ((sVar7 == -1) && (-1 < *(short *)(iVar8 + 0xd2))) {
        sVar7 = sVar6;
      }
      if (sVar4 < *(short *)(iVar8 + 0xd2)) {
        if ((double)*(float *)(iVar9 + 0x11a) <= (double)*(float *)(iVar9 + 0xea)) {
          if (dVar12 < (double)*(float *)(iVar9 + 0x11a)) {
            cVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar12,dVar11,param_1);
            if (cVar5 != '\0') {
              sVar4 = *(short *)(iVar8 + 0xd2);
              lVar10 = 1;
              dVar13 = dVar11;
            }
          }
          else {
            lVar10 = 1;
            dVar13 = dVar11;
            sVar4 = *(short *)(iVar8 + 0xd2);
          }
        }
      }
    }
    dVar11 = (double)_AddAngle(dVar11,(double)*(float *)(puVar2 + 0x1c));
    iVar8 = iVar8 + 2;
    iVar9 = iVar9 + 4;
    sVar6 = sVar6 + 1;
  }
  if ((lVar10 == 0) && (sVar7 != 0)) {
    lVar10 = 1;
    dVar13 = (double)(*(float *)(puVar2 + 0x1c) *
                     (float)((double)CONCAT44(0x43300000,(int)sVar7 ^ 0x80000000) -
                            **(double **)((int)uVar3 + -29000)));
  }
  if (lVar10 != 0) {
    fVar1 = *(float *)(puVar2 + 4);
    *(undefined1 *)(param_1 + 0xcd) = 0;
    if (dVar13 <= (double)fVar1) {
      if (dVar13 <= (double)*(float *)(puVar2 + 0x14)) {
        *(float *)(param_1 + 0xc4) = *(float *)(puVar2 + 0x14);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
        _DoForward__21RobotWorkerControllerFv(param_1);
      }
      else {
        *(float *)(param_1 + 0xc4) = (float)(dVar13 * (double)*(float *)(param_1 + 200));
        *(undefined1 *)(param_1 + 0xcc) = 0;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
        _DoForwardTurn__21RobotWorkerControllerFv(param_1);
      }
    }
    else {
      *(float *)(param_1 + 0xc4) =
           (float)(dVar13 - (double)*(float *)(puVar2 + 0x20)) * *(float *)(param_1 + 200);
      *(undefined1 *)(param_1 + 0xcc) = 1;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
      _DoForwardTurn__21RobotWorkerControllerFv(param_1);
    }
    sVar4 = _GetRandom(0x14);
    *(short *)(param_1 + 0xac) = sVar4 + 0x15;
  }
  return lVar10;
}


// ==== .FindClearBackwardDirection__18Builder3ControllerFv @ 10069150 ====

longlong .debug::_FindClearBackwardDirection__18Builder3ControllerFv(int param_1)

{
  undefined *puVar1;
  char cVar3;
  short sVar2;
  short sVar4;
  longlong lVar5;
  int iVar6;
  int iVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  
  puVar1 = PTR_DAT_100ab28c;
  iVar6 = param_1 + 6;
  dVar10 = (double)*(float *)(PTR_DAT_100ab28c + 0x24);
  iVar7 = param_1 + 0xc;
  dVar8 = (double)*(float *)(PTR_DAT_100ab28c + 0x14);
  lVar5 = 0;
  sVar2 = 10;
  sVar4 = 3;
  dVar9 = (double)DAT_100b7748;
  while( true ) {
    if (9 < sVar4) break;
    if (sVar2 < *(short *)(iVar6 + 0xd2)) {
      if ((double)*(float *)(iVar7 + 0x11a) <= (double)*(float *)(iVar7 + 0xea)) {
        if (dVar9 < (double)*(float *)(iVar7 + 0x11a)) {
          cVar3 = _IsDirectionClear__21RobotWorkerControllerFff(dVar9,dVar10,param_1);
          if (cVar3 != '\0') {
            sVar2 = *(short *)(iVar6 + 0xd2);
            lVar5 = 1;
            dVar8 = dVar10;
          }
        }
        else {
          lVar5 = 1;
          dVar8 = dVar10;
          sVar2 = *(short *)(iVar6 + 0xd2);
        }
      }
    }
    dVar10 = (double)_AddAngle(dVar10,(double)*(float *)(puVar1 + 0x1c));
    iVar6 = iVar6 + 2;
    iVar7 = iVar7 + 4;
    sVar4 = sVar4 + 1;
  }
  if (lVar5 != 0) {
    dVar10 = (double)*(float *)(puVar1 + 4);
    *(undefined1 *)(param_1 + 0xcd) = 0;
    if (dVar8 <= dVar10) {
      if (dVar10 == dVar8) {
        *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(puVar1 + 0x14);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
        _DoBackward__18Builder3ControllerFv(param_1);
      }
      else {
        *(float *)(param_1 + 0xc4) = (float)(dVar8 - dVar10) * *(float *)(param_1 + 200);
        *(undefined1 *)(param_1 + 0xcc) = 1;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
        _DoBackwardTurn__21RobotWorkerControllerFv(param_1);
      }
    }
    else {
      *(float *)(param_1 + 0xc4) =
           (float)(dVar8 - dVar10) * *(float *)(puVar1 + 0x10) * *(float *)(param_1 + 200);
      *(undefined1 *)(param_1 + 0xcc) = 0;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
      _DoBackwardTurn__21RobotWorkerControllerFv(param_1);
    }
    sVar2 = _GetRandom(0x14);
    *(short *)(param_1 + 0xac) = sVar2 + 0x15;
  }
  return lVar5;
}


// ==== .DoMethod__18Builder3ControllerFUlUl @ 10069390 ====

void .debug::_DoMethod__18Builder3ControllerFUlUl(int param_1,int param_2)

{
  if (param_2 == 0x7d8) {
    if (*(char *)(param_1 + 0x172) == '\0') {
      if (*(float *)(PTR_DAT_100ab28c + 0x14) == *(float *)(param_1 + 0xc4)) {
        _DoBackward__18Builder3ControllerFv();
      }
      else if (*(char *)(param_1 + 0xcd) == '\0') {
        _DoBackwardTurn__21RobotWorkerControllerFv();
      }
      else {
        _DoForwardTurn__21RobotWorkerControllerFv();
      }
    }
    else if (*(float *)(PTR_DAT_100ab28c + 0x14) == *(float *)(param_1 + 0xc4)) {
      _DoForward__21RobotWorkerControllerFv();
    }
    else if (*(char *)(param_1 + 0xcd) == '\0') {
      _DoForwardTurn__21RobotWorkerControllerFv();
    }
    else {
      _DoBackwardTurn__21RobotWorkerControllerFv();
    }
  }
  else {
    _DoMethod__21RobotWorkerControllerFUlUl();
  }
  return;
}


// ==== .DoBackward__18Builder3ControllerFv @ 10069490 ====

void .debug::_DoBackward__18Builder3ControllerFv(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  char cVar2;
  undefined8 uVar3;
  
  puVar1 = PTR_DAT_100ab28c;
  uVar3 = _ComputeMoveDistance__21RobotWorkerControllerFf((double)*(float *)PTR_DAT_100ab28c);
  cVar2 = _IsDirectionClear__21RobotWorkerControllerFff
                    (uVar3,(double)*(float *)(puVar1 + 4),param_1);
  if ((cVar2 == '\0') ||
     (cVar2 = _IsDirectionSafe__21RobotWorkerControllerFff
                        (uVar3,(double)*(float *)(puVar1 + 4),param_1), cVar2 == '\0')) {
    if (*(char *)(param_1 + 0xcc) == '\0') {
      *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(puVar1 + 0x2c);
    }
    else {
      *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(puVar1 + 0x28);
    }
    *(undefined1 *)(param_1 + 0xcd) = 0;
  }
  else {
    _MoveByZ__5ThingFfUc(uVar3,*(undefined4 *)(param_1 + 0xc),param_2,0);
  }
  return;
}
