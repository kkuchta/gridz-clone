// ==== .__ct__23AttackerRobotControllerFv @ 10071090 ====

undefined4 * .debug::___ct__23AttackerRobotControllerFv(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined **ppuVar2;
  
  ppuVar2 = &_toc;
  ___ct__21RobotWorkerControllerFv();
  puVar1 = (undefined4 *)ppuVar2[-0x1c2c];
  *param_1 = ppuVar2 + 0x54e;
  param_1[0x2f] = *puVar1;
  *(undefined4 *)((int)param_1 + 0x172) = 0;
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200(param_1,0x867);
  *(undefined1 *)(param_1 + 99) = 0;
  *(undefined4 *)((int)param_1 + 0x18e) = 0;
  return param_1;
}


// ==== .__dt__23AttackerRobotControllerFv @ 10071140 ====

undefined4 * .debug::___dt__23AttackerRobotControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3908;
    ___dt__21RobotWorkerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DoNormalMove__23AttackerRobotControllerFv @ 100711e0 ====

void .debug::_DoNormalMove__23AttackerRobotControllerFv(int param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  char cVar3;
  double dVar4;
  undefined1 auStack_30 [12];
  undefined1 local_24 [36];
  
  puVar1 = PTR_DAT_100ab320;
  ppuVar2 = &_toc;
  if (*(int *)(param_1 + 0xc) != 0) {
    dVar4 = (double)*(float *)(PTR_DAT_100ab320 + 4);
    _ImpetusTo__5ThingFfffUc(dVar4,dVar4,dVar4);
    cVar3 = _IsPinned__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
    if (cVar3 == '\0') {
      *(undefined4 *)(param_1 + 0xb8) = 900;
      _CheckTarget__21RobotWorkerControllerFv(param_1);
      if (*(int *)(param_1 + 0x7e) == 0) {
        cVar3 = _ComputeTargetPosition__23AttackerRobotControllerFP5RwV3d(param_1,auStack_30);
        if (cVar3 == '\0') {
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
          cVar3 = FUN_100a3200(param_1);
          if (cVar3 == '\0') {
            if (*(int *)(param_1 + 0x158) == 0x869) {
              cVar3 = _HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df
                                ((double)*(float *)(puVar1 + 8),param_1,
                                 *(undefined4 *)(param_1 + 0xc),local_24);
              if (cVar3 != '\0') {
                *(bool *)(param_1 + 0x18c) = *(char *)(param_1 + 0x18c) == '\0';
              }
            }
            else if (*(int *)(param_1 + 0x158) == 0x86c) {
              _HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df
                        ((double)*(float *)(puVar1 + 0xc),param_1,*(undefined4 *)(param_1 + 0xc),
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
                  ((double)*(float *)(puVar1 + 4),param_1,*(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  return;
}


// ==== .MakeObject__23AttackerRobotControllerFP9WorldItem @ 100713d0 ====

longlong .debug::_MakeObject__23AttackerRobotControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x192);
  if (lVar1 != 0) {
    ___ct__23AttackerRobotControllerFv();
  }
  return lVar1;
}


// ==== .PossibleTarget__23AttackerRobotControllerFP5Thing @ 10071460 ====

void .debug::_PossibleTarget__23AttackerRobotControllerFP5Thing(int param_1,longlong param_2)

{
  int iVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  
  if ((param_2 != 0) && (*(int *)(param_1 + 0xc) != 0)) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
    FUN_100a3200();
    iVar1 = *(int *)(param_1 + 0x158);
    if (iVar1 == 0x86a) {
      sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
      sVar4 = _GetOwner__11PieceSpriteFv(param_2);
      if (sVar4 != sVar3) {
        sVar3 = _GetType__5ThingFv(param_2);
        sVar4 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xc));
        if ((sVar3 < 0x2d) || (0x31 < sVar3)) {
          _PossibleTarget__16FollowControllerFP5Thing(param_1,param_2);
        }
        else if (sVar3 < sVar4) {
          _PossibleTarget__16FollowControllerFP5Thing(param_1,param_2);
        }
      }
    }
    else {
      if (iVar1 < 0x86a) {
        if (iVar1 == 0x868) {
          sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
          sVar4 = _GetOwner__11PieceSpriteFv(param_2);
          if (sVar4 != sVar3) {
            _PossibleTarget__16FollowControllerFP5Thing(param_1,param_2);
            return;
          }
          if (*(int *)(param_1 + 0x172) != 0) {
            return;
          }
          sVar3 = _GetType__5ThingFv(param_2);
          if ((sVar3 < 0x2d) || (0x31 < sVar3)) {
            *(int *)(param_1 + 0x172) = (int)param_2;
            uVar2 = _GetObjectID__9GDCObjectFv(param_2);
            *(undefined2 *)(param_1 + 0x176) = uVar2;
            return;
          }
          return;
        }
        if ((iVar1 < 0x868) && (iVar1 < 0x867)) {
          return;
        }
      }
      else if (iVar1 != 0x86c) {
        if (0x86b < iVar1) {
          return;
        }
        sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
        sVar4 = _GetOwner__11PieceSpriteFv(param_2);
        if (sVar4 == sVar3) {
          return;
        }
        sVar3 = _GetType__5ThingFv(param_2);
        if (sVar3 < 0x32) {
          return;
        }
        if (sVar3 < 0x37) {
          _PossibleTarget__16FollowControllerFP5Thing(param_1,param_2);
          return;
        }
        return;
      }
      sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
      sVar4 = _GetOwner__11PieceSpriteFv(param_2);
      if (sVar4 != sVar3) {
        _PossibleTarget__16FollowControllerFP5Thing(param_1,param_2);
      }
    }
  }
  return;
}


// ==== .ComputeTargetPosition__23AttackerRobotControllerFP5RwV3d @ 100716e0 ====

ulonglong .debug::_ComputeTargetPosition__23AttackerRobotControllerFP5RwV3d
                    (int param_1,undefined8 param_2)

{
  ulonglong uVar1;
  
  uVar1 = _ValidateObjectID__FP9GDCObjects
                    (*(undefined4 *)(param_1 + 0x172),*(undefined2 *)(param_1 + 0x176));
  if ((uVar1 & 0xff) != 0) {
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x172),param_2);
  }
  return uVar1;
}


// ==== .RotateGuardLocation__23AttackerRobotControllerFv @ 100717a0 ====

void .debug::_RotateGuardLocation__23AttackerRobotControllerFv(void)

{
  return;
}


// ==== .GetGuardTarget__23AttackerRobotControllerFv @ 100717f0 ====

undefined4 .debug::_GetGuardTarget__23AttackerRobotControllerFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x172);
}


// ==== .SetTargetPriority__23AttackerRobotControllerFs @ 10071840 ====

void .debug::_SetTargetPriority__23AttackerRobotControllerFs(int param_1,short param_2)

{
  undefined4 uVar1;
  undefined **ppuVar2;
  short sVar5;
  ulonglong uVar3;
  int iVar4;
  undefined2 uVar6;
  
  uVar1 = DAT_100b7720;
  ppuVar2 = &_toc;
  iVar4 = (int)param_2;
  *(int *)(param_1 + 0x158) = iVar4;
  if (iVar4 == 0x869) {
    *(undefined4 *)(param_1 + 0x172) = 0;
    *(undefined2 *)(param_1 + 0x176) = 0xffff;
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),param_1 + 0x15c);
    uVar3 = _FindFurthestPost__5BoardFP5ThingUcP5Thing
                      (ppuVar2[0x19bb],*(undefined4 *)(param_1 + 0xc),1,0);
    if ((uVar3 & 0xffffffff) == 0) {
      *(undefined4 *)(param_1 + 0x158) = 0x86c;
    }
    else {
      _GetPosition__5ThingFP5RwV3d(uVar3,param_1 + 0x180);
      *(undefined1 *)(param_1 + 0x18c) = 1;
    }
  }
  else if (iVar4 < 0x869) {
    if (param_2 == 0x867) {
      *(undefined4 *)(param_1 + 0x172) = 0;
      *(undefined2 *)(param_1 + 0x176) = 0xffff;
    }
    else if (((0x866 < param_2) &&
             (sVar5 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc)), sVar5 == 1)) &&
            (uVar3 = _GetSelector__13PowerGridGameFv(uVar1), (uVar3 & 0xffffffff) != 0)) {
      iVar4 = _GetNextSelection__12UIPGSelectorFUcs(uVar3,1,1);
      *(int *)(param_1 + 0x172) = iVar4;
      if (iVar4 != 0) {
        uVar6 = _GetObjectID__9GDCObjectFv();
        *(undefined2 *)(param_1 + 0x176) = uVar6;
      }
    }
  }
  else if (param_2 == 0x86c) {
    *(undefined4 *)(param_1 + 0x172) = 0;
    *(undefined2 *)(param_1 + 0x176) = 0xffff;
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),param_1 + 0x15c);
  }
  return;
}


// ==== .AddObstacleThing__23AttackerRobotControllerFP5Thing @ 100719e0 ====

void .debug::_AddObstacleThing__23AttackerRobotControllerFP5Thing(int param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  undefined8 uVar3;
  double dVar4;
  
  sVar1 = _GetOwner__11PieceSpriteFv(param_2);
  sVar2 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  if (sVar1 == sVar2) {
    sVar1 = -0x19;
    goto LAB_10071ad4;
  }
  sVar1 = _GetType__5ThingFv(param_2);
  if (sVar1 < 0x32) {
    if (0x2c < sVar1) {
      sVar2 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xc));
      if (sVar2 < sVar1) {
        sVar1 = (sVar1 + -0x2c) * -0x14;
      }
      else {
        sVar1 = (sVar1 + -0x2c) * 0x14;
      }
      goto LAB_10071ad4;
    }
    if (0x27 < sVar1) {
      sVar1 = (sVar1 + -0x27) * 10;
      goto LAB_10071ad4;
    }
  }
  else if (sVar1 < 0x37) {
    sVar1 = (sVar1 + -0x31) * 0x28;
    goto LAB_10071ad4;
  }
  sVar1 = 0;
LAB_10071ad4:
  if (sVar1 != 0) {
    uVar3 = _AngleToTarget__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    dVar4 = (double)_GetDistanceTo__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    _AddObstacle__21RobotWorkerControllerFffs((double)(float)dVar4,uVar3,param_1);
    if ((0 < sVar1) && (4 < *(int *)(param_1 + 0xa6))) {
      *(undefined4 *)(param_1 + 0xa6) = 4;
    }
  }
  return;
}


// ==== .ScanBoard__23AttackerRobotControllerFv @ 10071ba0 ====

void .debug::_ScanBoard__23AttackerRobotControllerFv(void)

{
  return;
}


// ==== .TurnToBestDirection__23AttackerRobotControllerFP5Thing @ 10071be0 ====

undefined8 .debug::_TurnToBestDirection__23AttackerRobotControllerFP5Thing(void)

{
  return 0;
}


// ==== .GuideRobot__23AttackerRobotControllerFlf @ 10071c40 ====

void .debug::_GuideRobot__23AttackerRobotControllerFlf(undefined8 param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined **ppuVar2;
  int iVar3;
  undefined8 extraout_f1;
  double dVar4;
  undefined8 uVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  undefined8 uVar9;
  
  ppuVar2 = &_toc;
  iVar3 = FUN_1009c618();
  uVar9 = extraout_f1;
  if ((1 < (int)(uint)param_2) && (*(int *)(iVar3 + 0x158) == 0x869)) {
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(iVar3 + 0xc),iVar3 + 0x15c);
    dVar4 = (double)_GetGears__11PieceSpriteFv(*(undefined4 *)(iVar3 + 0xc));
    dVar8 = (double)(float)(dVar4 * (double)(float)((double)CONCAT44(0x43300000,
                                                                     (uint)param_2 ^ 0x80000000) -
                                                   *(double *)ppuVar2[-0x1c2d]));
    uVar5 = _GetRotationY__5ThingFv(*(undefined4 *)(iVar3 + 0xc));
    dVar4 = (double)_FastSinDegrees();
    dVar6 = (double)_FastCosDegrees(uVar5);
    dVar7 = *(double *)ppuVar2[-0x1c2d];
    uVar1 = *(undefined4 *)(ppuVar2[-0x1c2c] + 4);
    *(float *)(iVar3 + 0x180) =
         *(float *)(iVar3 + 0x15c) -
         (float)((double)CONCAT44(0x43300000,(int)(dVar8 * dVar4) ^ 0x80000000) - dVar7);
    *(undefined4 *)(iVar3 + 0x184) = uVar1;
    *(float *)(iVar3 + 0x188) =
         *(float *)(iVar3 + 0x164) -
         (float)((double)CONCAT44(0x43300000,(int)(dVar8 * dVar6) ^ 0x80000000) - dVar7);
    *(undefined1 *)(iVar3 + 0x18c) = 1;
  }
  _GuideRobot__21RobotWorkerControllerFlf(uVar9,iVar3,param_2);
  FUN_1009c668();
  return;
}


// ==== .PrivateChange__23AttackerRobotControllerFP5Thing @ 10071dd0 ====

void .debug::_PrivateChange__23AttackerRobotControllerFP5Thing(int param_1)

{
  longlong lVar1;
  
  lVar1 = (ulonglong)*(uint *)(param_1 + 0x18e) - (ulonglong)DAT_100b8a5c;
  *(int *)(param_1 + 0x18e) = (int)lVar1;
  if (lVar1 < 1) {
    *(undefined4 *)(param_1 + 0x18e) = 0;
  }
  _PrivateChange__21RobotWorkerControllerFP5Thing();
  return;
}


// ==== .CanAttack__23AttackerRobotControllerFv @ 10071e60 ====

undefined8 .debug::_CanAttack__23AttackerRobotControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0x18e) < 1) {
    *(undefined4 *)(param_1 + 0x18e) = 0x1e;
    return 1;
  }
  return 0;
}


// ==== .CheckTileObstacles__23AttackerRobotControllerFv @ 10071ec0 ====

void .debug::_CheckTileObstacles__23AttackerRobotControllerFv(int param_1)

{
  undefined *puVar1;
  short sVar2;
  short local_20;
  short local_1e;
  undefined1 auStack_1c [28];
  
  puVar1 = PTR_DAT_100ab320;
  _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_1c);
  _World2Tile(auStack_1c,&local_20,&local_1e);
  sVar2 = _GetTileOwner__5BoardFll(DAT_100b8abc,(longlong)local_20 + -1,local_1e);
  if (sVar2 == 0) {
    _AddObstacle__21RobotWorkerControllerFffs
              ((double)DAT_100b774c,(double)*(float *)(puVar1 + 0x10),param_1);
  }
  sVar2 = _GetTileOwner__5BoardFll(DAT_100b8abc,(longlong)local_20 + 1,local_1e);
  if (sVar2 == 0) {
    _AddObstacle__21RobotWorkerControllerFffs
              ((double)DAT_100b774c,(double)*(float *)(puVar1 + 0x14),param_1);
  }
  sVar2 = _GetTileOwner__5BoardFll(DAT_100b8abc,local_20,(longlong)local_1e + -1);
  if (sVar2 == 0) {
    _AddObstacle__21RobotWorkerControllerFffs
              ((double)DAT_100b774c,(double)*(float *)(puVar1 + 4),param_1);
  }
  sVar2 = _GetTileOwner__5BoardFll(DAT_100b8abc,local_20,(longlong)local_1e + 1);
  if (sVar2 == 0) {
    _AddObstacle__21RobotWorkerControllerFffs
              ((double)DAT_100b774c,(double)*(float *)(puVar1 + 0x18),param_1);
  }
  return;
}
