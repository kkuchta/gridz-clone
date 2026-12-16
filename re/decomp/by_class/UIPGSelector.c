// ==== .__ct__12UIPGSelectorFv @ 10074350 ====

undefined4 * .debug::___ct__12UIPGSelectorFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__16UIGroundLocationFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c1d];
  *param_1 = ppuVar3 + 0x624;
  uVar1 = *puVar2;
  *(undefined2 *)(param_1 + 0x3c) = 0;
  param_1[0x3e] = 0;
  param_1[0x40] = 0;
  param_1[0x48] = 0;
  *(undefined1 *)((int)param_1 + 0xf6) = 0;
  *(undefined1 *)((int)param_1 + 0xf7) = 0;
  param_1[0x3f] = 0;
  *(undefined4 *)((int)param_1 + 0xf2) = uVar1;
  param_1[0x4d] = 0;
  param_1[0x4e] = 0;
  param_1[0x4f] = 0;
  param_1[0x52] = 0;
  *(undefined1 *)(param_1 + 0x49) = 0;
  return param_1;
}


// ==== .__dt__12UIPGSelectorFv @ 10074400 ====

undefined4 * .debug::___dt__12UIPGSelectorFv(undefined4 *param_1,short param_2)

{
  undefined *puVar1;
  
  puVar1 = PTR_PTR_100aaeb4;
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3c60;
    if (param_1[0x4d] != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(param_1[0x4d],puVar1,0);
      if (param_1[0x4d] != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_1[0x4d],1);
      }
      param_1[0x4d] = 0;
    }
    if (param_1[0x4e] != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(param_1[0x4e],puVar1,0);
      if (param_1[0x4e] != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_1[0x4e],1);
      }
      param_1[0x4e] = 0;
    }
    if (param_1[0x4f] != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(param_1[0x4f],puVar1,0);
      if (param_1[0x4f] != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_1[0x4f],1);
      }
      param_1[0x4f] = 0;
    }
    param_1[0x52] = 0;
    if (param_1[0x3e] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0x3e],1);
      param_1[0x3e] = 0;
    }
    param_1[0x48] = 0;
    if (param_1[0x40] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0x40],1);
      param_1[0x40] = 0;
    }
    ___dt__16UIGroundLocationFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PossibleTarget__12UIPGSelectorFP5Thing @ 100745f0 ====

void .debug::_PossibleTarget__12UIPGSelectorFP5Thing(int param_1,undefined8 param_2)

{
  short sVar3;
  int iVar2;
  undefined2 uVar4;
  ulonglong uVar1;
  undefined4 uVar5;
  double dVar6;
  double dVar7;
  undefined1 auStack_60 [12];
  undefined1 auStack_54 [12];
  undefined1 auStack_48 [12];
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  
  sVar3 = _GetOwner__11PieceSpriteFv(param_2);
  if (sVar3 == 1) {
    if (*(char *)(param_1 + 0xe8) == '\0') {
      iVar2 = _GetController__5ThingFv(param_2);
      if ((iVar2 == 0) || (sVar3 = _GetCurrentStateID__10ControllerFv(), sVar3 != 0x3e9)) {
        uVar5 = (undefined4)param_2;
        if (*(int *)(param_1 + 0xe0) == 0) {
          *(undefined4 *)(param_1 + 0xe0) = uVar5;
          uVar4 = _GetObjectID__9GDCObjectFv(param_2);
          *(undefined2 *)(param_1 + 0xf0) = uVar4;
        }
        else {
          sVar3 = _GetObjectID__9GDCObjectFv();
          if (*(short *)(param_1 + 0xf0) == sVar3) {
            _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_60);
            _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xe0),auStack_54);
            _GetPosition__5ThingFP5RwV3d(param_2,auStack_48);
            _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_60,auStack_54,&local_3c);
            dVar6 = .glue::sqrt((double)(local_34 * local_34 +
                                        local_3c * local_3c + local_38 * local_38));
            dVar7 = (double)(float)dVar6;
            _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_60,auStack_48,&local_30);
            dVar6 = .glue::sqrt((double)(local_28 * local_28 +
                                        local_30 * local_30 + local_2c * local_2c));
            if ((double)(float)dVar6 < dVar7) {
              *(undefined4 *)(param_1 + 0xe0) = uVar5;
              uVar4 = _GetObjectID__9GDCObjectFv(param_2);
              *(undefined2 *)(param_1 + 0xf0) = uVar4;
            }
          }
          else {
            *(undefined4 *)(param_1 + 0xe0) = uVar5;
            uVar4 = _GetObjectID__9GDCObjectFv(param_2);
            *(undefined2 *)(param_1 + 0xf0) = uVar4;
          }
        }
        if (((*(int *)(param_1 + 0xe0) != 0) && (*(int *)(param_1 + 0xe4) != 0)) &&
           (uVar1 = _GetController__5ThingFv(), (uVar1 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
          FUN_100a3200(uVar1,*(undefined4 *)(param_1 + 0xe0));
        }
      }
    }
    else {
      _CheckForAnotherSelection__12UIPGSelectorFP5Thing(param_1,param_2);
    }
  }
  return;
}


// ==== .EndDrag__12UIPGSelectorFUc @ 10074820 ====

void .debug::_EndDrag__12UIPGSelectorFUc(int param_1,ulonglong param_2)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  char cVar5;
  longlong lVar4;
  double dVar6;
  double dVar7;
  undefined1 auStack_40 [4];
  float local_3c;
  
  puVar3 = PTR_DAT_100ab35c;
  if (*(char *)(param_1 + 0xe8) == '\0') {
    _CheckCommandMenu__12UIPGSelectorFUc(param_1,1);
  }
  else {
    if (*(int *)(param_1 + 0xe0) == 0) {
      _HandleDragRect__12UIPGSelectorFUc();
    }
    else {
      cVar5 = _ValidateObjectID__FP9GDCObjects
                        (*(int *)(param_1 + 0xe0),*(undefined2 *)(param_1 + 0xf0));
      if (cVar5 == '\0') {
        *(undefined4 *)(param_1 + 0xe0) = 0;
        param_2 = 1;
      }
      else {
        _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(param_1 + 0xb4,param_1 + 0xc0,param_1 + 0xcc);
        dVar7 = (double)(*(float *)(puVar3 + 4) *
                        (*(float *)(param_1 + 0xcc) + *(float *)(param_1 + 0xd4)));
        if (dVar7 < (double)*(float *)puVar3) {
          dVar7 = -dVar7;
        }
        fVar1 = *(float *)puVar3;
        *(float *)(param_1 + 0xd8) = fVar1;
        if (fVar1 == *(float *)(param_1 + 0xd4)) {
          if (*(float *)(param_1 + 0xcc) <= fVar1) {
            *(undefined4 *)(param_1 + 0xd8) = *(undefined4 *)(puVar3 + 0x14);
          }
          else {
            *(undefined4 *)(param_1 + 0xd8) = *(undefined4 *)(puVar3 + 0x10);
          }
        }
        else {
          dVar6 = .glue::atan((double)(*(float *)(param_1 + 0xcc) / *(float *)(param_1 + 0xd4)));
          fVar1 = *(float *)(puVar3 + 8);
          fVar2 = *(float *)puVar3;
          *(float *)(param_1 + 0xd8) = (float)dVar6 * fVar1;
          dVar6 = (double)_AddAngle((double)((float)dVar6 * fVar1),(double)fVar2);
          *(float *)(param_1 + 0xd8) = (float)dVar6;
          if (*(float *)puVar3 < *(float *)(param_1 + 0xd4)) {
            dVar6 = (double)_AddAngle((double)*(float *)(param_1 + 0xd8),
                                      (double)*(float *)(puVar3 + 0xc));
            *(float *)(param_1 + 0xd8) = (float)dVar6;
          }
        }
        if (*(int *)(param_1 + 0xc) != 0) {
          _GetRotation__5ThingFP5RwV3d(*(int *)(param_1 + 0xc),auStack_40);
          dVar6 = (double)_AddAngle((double)*(float *)(param_1 + 0xd8),(double)local_3c);
          *(float *)(param_1 + 0xd8) = (float)dVar6;
        }
        lVar4 = _GetController__5ThingFv(*(undefined4 *)(param_1 + 0xe0));
        if (lVar4 != 0) {
          cVar5 = _CheckCommandMenu__12UIPGSelectorFUc(param_1,param_2);
          if ((param_2 & 0xff) == 0) {
            if (cVar5 == '\0') {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
              FUN_100a3200((double)*(float *)(param_1 + 0xd8),lVar4,1);
            }
            else {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
              FUN_100a3200((double)*(float *)(param_1 + 0xf2),lVar4,1);
            }
          }
          else {
            if (cVar5 == '\0') {
              if ((double)*(float *)(puVar3 + 0x18) <= dVar7) {
                FUN_100a3200((double)*(float *)(param_1 + 0xd8),lVar4,(int)dVar7 << 1);
                _PlayGuideEndSound__21RobotWorkerControllerFv(lVar4);
              }
            }
            else {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
              FUN_100a3200((double)*(float *)(param_1 + 0xf2),lVar4,1);
            }
            _SelectPiece__12UIPGSelectorFP11PieceSpriteUc(param_1,*(undefined4 *)(param_1 + 0xe0),0)
            ;
          }
        }
      }
    }
    if ((param_2 & 0xff) != 0) {
      *(undefined1 *)(param_1 + 0xe8) = 0;
      *(undefined1 *)(param_1 + 0xf7) = 0;
    }
    *(undefined1 *)(param_1 + 0xf6) = 0;
  }
  return;
}


// ==== .PrivateChange__12UIPGSelectorFP5Thing @ 10074b00 ====

void .debug::_PrivateChange__12UIPGSelectorFP5Thing(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  char cVar3;
  ulonglong uVar2;
  
  uVar1 = DAT_100b7720;
  cVar3 = _SelectionToolSelected__13PowerGridGameFv(DAT_100b7720);
  if (cVar3 == '\0') {
    if (*(int *)(param_1 + 0xe4) != 0) {
      uVar2 = _GetController__5ThingFv();
      if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        FUN_100a3200(uVar2,0);
      }
    }
  }
  _ValidateClosestThing__12UIPGSelectorFv(param_1);
  cVar3 = _IsGameOver__13PowerGridGameFv(uVar1);
  if (cVar3 != '\0') {
    *(undefined1 *)(param_1 + 0xea) = 1;
    *(undefined4 *)(param_1 + 0xe0) = 0;
  }
  _PrivateChange__16UIGroundLocationFP5Thing(param_1,param_2);
  return;
}


// ==== .StartDrag__12UIPGSelectorFv @ 10074c00 ====

undefined8 .debug::_StartDrag__12UIPGSelectorFv(int param_1)

{
  int iVar1;
  double dVar2;
  
  *(undefined1 *)(param_1 + 0xe8) = 1;
  *(undefined4 *)(param_1 + 0xc0) = *(undefined4 *)(param_1 + 0xb4);
  *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(param_1 + 0xb8);
  *(undefined4 *)(param_1 + 200) = *(undefined4 *)(param_1 + 0xbc);
  *(undefined2 *)(param_1 + 0x11c) = *(undefined2 *)(param_1 + 0xdc);
  *(undefined2 *)(param_1 + 0x11e) = *(undefined2 *)(param_1 + 0xde);
  *(undefined4 *)(param_1 + 0xec) = 0;
  if (*(int *)(param_1 + 0xe0) == 0) {
    if (*(char *)(param_1 + 0xea) == '\0') {
      _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),param_1 + 0x104);
      *(undefined1 *)(param_1 + 0xf7) = 1;
      _UnselectPieces__12UIPGSelectorFv(param_1);
    }
  }
  else {
    _SelectPiece__12UIPGSelectorFP11PieceSpriteUc(param_1,*(int *)(param_1 + 0xe0),1);
    if (*(int *)(param_1 + 0xe0) != 0) {
      *(undefined1 *)(param_1 + 0xf6) = 1;
      *(undefined4 *)(param_1 + 0x130) = 6;
      dVar2 = (double)_GetRotationY__5ThingFv(*(undefined4 *)(param_1 + 0xe0));
      *(float *)(param_1 + 0xf2) = (float)dVar2;
      iVar1 = _GetController__5ThingFv(*(undefined4 *)(param_1 + 0xe0));
      if (iVar1 != 0) {
        _PlayGuideStartSound__21RobotWorkerControllerFv();
      }
    }
  }
  return 1;
}


// ==== .SelectPiece__12UIPGSelectorFP11PieceSpriteUc @ 10074d30 ====

void .debug::_SelectPiece__12UIPGSelectorFP11PieceSpriteUc
               (int param_1,ulonglong param_2,char param_3)

{
  ulonglong uVar1;
  char cVar4;
  int iVar2;
  undefined2 uVar3;
  uint local_3c;
  
  if (*(int *)(param_1 + 0xf8) == 0) {
    uVar1 = FUN_1009c350(0x20);
    if (uVar1 != 0) {
      ___ct__15KeyedCollectionFv();
    }
    *(int *)(param_1 + 0xf8) = (int)uVar1;
    if ((uVar1 & 0xffffffff) == 0) {
      uVar3 = .glue::MemError();
      _ErrorTerminate(uVar3,(ulonglong)local_3c + 0x18f0);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,10);
    }
  }
  if (((param_2 & 0xffffffff) != 0) && (*(int *)(param_1 + 0xf8) != 0)) {
    cVar4 = _GetSelect__11PieceSpriteFv(param_2);
    if ((cVar4 == '\0') && (*(char *)(param_1 + 0xf7) == '\0')) {
      _UnselectPieces__12UIPGSelectorFv(param_1);
    }
    if ((param_3 != '\0') && (cVar4 = _GetSelect__11PieceSpriteFv(param_2), cVar4 != '\0')) {
      iVar2 = _GetCurrentKeyboardSnapShot();
      if ((*(byte *)(iVar2 + 7) & 1) == 0) {
        return;
      }
      _SetSelect__11PieceSpriteFUc(param_2,0);
      uVar3 = _GetObjectID__9GDCObjectFv(param_2);
      _RemoveFromKey__15KeyedCollectionFUl(*(undefined4 *)(param_1 + 0xf8),uVar3);
      *(undefined4 *)(param_1 + 0xe0) = 0;
      *(undefined2 *)(param_1 + 0xf0) = 0xffff;
      return;
    }
    _SetSelect__11PieceSpriteFUc(param_2,1);
    uVar3 = _GetObjectID__9GDCObjectFv(param_2);
    _AddWithKey__15KeyedCollectionFlUl(*(undefined4 *)(param_1 + 0xf8),param_2,uVar3);
    *(undefined4 *)(param_1 + 0xfc) = 0;
  }
  return;
}


// ==== .UnselectPieces__12UIPGSelectorFv @ 10074f10 ====

void .debug::_UnselectPieces__12UIPGSelectorFv(int param_1)

{
  undefined **ppuVar1;
  int iVar2;
  int local_3c;
  
  ppuVar1 = &_toc;
  if ((*(int *)(param_1 + 0xf8) != 0) &&
     (iVar2 = _GetCurrentKeyboardSnapShot(), (*(byte *)(iVar2 + 7) & 1) == 0)) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(undefined4 *)(param_1 + 0xf8),ppuVar1[-0x1d48],*(undefined4 *)(param_1 + 0xf8));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(undefined4 *)(param_1 + 0xf8),*(undefined4 *)(local_3c + -0x7524),0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
  }
  return;
}


// ==== .ValidateClosestThing__12UIPGSelectorFv @ 10074fe0 ====

void .debug::_ValidateClosestThing__12UIPGSelectorFv(int param_1)

{
  undefined **ppuVar1;
  char cVar2;
  double dVar3;
  undefined1 auStack_20 [32];
  
  ppuVar1 = &_toc;
  if (*(char *)(param_1 + 0xe8) == '\0') {
    cVar2 = _ValidateObjectID__FP9GDCObjects
                      (*(undefined4 *)(param_1 + 0xe0),*(undefined2 *)(param_1 + 0xf0));
    if (cVar2 == '\0') {
      *(undefined4 *)(param_1 + 0xe0) = 0;
      *(undefined2 *)(param_1 + 0xf0) = 0xffff;
    }
    else {
      _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_20);
      dVar3 = (double)_GetDistanceTo__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xe0),auStack_20);
      if ((float)ppuVar1[0x14de] < (float)dVar3) {
        *(undefined4 *)(param_1 + 0xe0) = 0;
        *(undefined2 *)(param_1 + 0xf0) = 0xffff;
      }
    }
  }
  return;
}


// ==== .GetNextSelection__12UIPGSelectorFUcs @ 100750c0 ====

/* WARNING: Removing unreachable block (ram,0x100751ac) */
/* WARNING: Removing unreachable block (ram,0x100751e4) */
/* WARNING: Removing unreachable block (ram,0x100751f4) */
/* WARNING: Removing unreachable block (ram,0x10075200) */
/* WARNING: Removing unreachable block (ram,0x100751bc) */
/* WARNING: Removing unreachable block (ram,0x100751cc) */
/* WARNING: Removing unreachable block (ram,0x100751d8) */

undefined4 .debug::_GetNextSelection__12UIPGSelectorFUcs(int param_1)

{
  int iVar1;
  short sVar2;
  short sVar3;
  undefined1 local_30 [48];
  
  iVar1 = *(int *)(param_1 + 0xf8);
  if (iVar1 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(iVar1,PTR_PTR_100aaeb0,iVar1);
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    sVar2 = FUN_100a3200();
    sVar3 = 0;
    do {
      iVar1 = *(int *)(param_1 + 0xfc) + 1;
      *(int *)(param_1 + 0xfc) = iVar1;
      if (sVar2 <= iVar1) {
        *(undefined4 *)(param_1 + 0xfc) = 0;
      }
      _Get__14Collection_gdcFlPl
                (*(undefined4 *)(param_1 + 0xf8),*(undefined4 *)(param_1 + 0xfc),local_30);
      sVar3 = sVar3 + 1;
    } while ((int)sVar3 < (int)sVar2);
  }
  return 0;
}


// ==== .MakeRectSegments__12UIPGSelectorFv @ 10075270 ====

void .debug::_MakeRectSegments__12UIPGSelectorFv(int param_1)

{
  undefined *puVar1;
  ulonglong uVar2;
  undefined2 uVar4;
  undefined8 uVar3;
  short sVar5;
  double dVar6;
  int local_30;
  undefined1 auStack_2c [44];
  
  puVar1 = PTR_DAT_100ab35c;
  if (*(int *)(param_1 + 0x100) == 0) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    *(int *)(param_1 + 0x100) = (int)uVar2;
    if ((uVar2 & 0xffffffff) == 0) {
      uVar4 = .glue::MemError();
      _ErrorTerminate(uVar4,s__Could_Not_Allocate_Selected_Pie_100b3cc0 + 0x2d);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2,0xc);
    }
  }
  for (sVar5 = 0; sVar5 < 0xc; sVar5 = sVar5 + 1) {
    uVar3 = _GetMaker__4GameFv(DAT_100b7720);
    dVar6 = (double)*(float *)puVar1;
    _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
              (dVar6,dVar6,dVar6,uVar3,&local_30,auStack_2c,0x9c,6);
    if (local_30 != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200();
    }
  }
  _HideSelectionRect__12UIPGSelectorFv(param_1);
  _MakeSelectionRectSensor__12UIPGSelectorFv(param_1);
  return;
}


// ==== .HandleDragRect__12UIPGSelectorFUc @ 100753e0 ====

void .debug::_HandleDragRect__12UIPGSelectorFUc(int param_1,char param_2)

{
  float fVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  short sVar7;
  float *pfVar8;
  float *pfVar9;
  longlong lVar10;
  double dVar11;
  double dVar12;
  int local_c0;
  float local_bc;
  undefined4 local_b8;
  float local_b4;
  undefined4 local_9c;
  float local_98 [38];
  
  puVar4 = PTR_DAT_100ab35c;
  puVar5 = (undefined4 *)(PTR_DAT_100ab354 + -4);
  lVar10 = 0xc;
  puVar6 = &local_9c;
  do {
    puVar3 = puVar5 + 1;
    puVar5 = puVar5 + 2;
    uVar2 = *puVar5;
    puVar6[1] = *puVar3;
    puVar6 = puVar6 + 2;
    *puVar6 = uVar2;
    lVar10 = lVar10 + -1;
  } while (lVar10 != 0);
  if (*(int *)(param_1 + 0x100) != 0) {
    if (*(char *)(param_1 + 0xe9) == '\0') {
      local_bc = *(float *)(param_1 + 0x110);
      local_b4 = *(float *)(param_1 + 0x118);
    }
    else {
      _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),&local_bc);
      *(float *)(param_1 + 0x110) = local_bc;
      *(undefined4 *)(param_1 + 0x114) = local_b8;
      *(float *)(param_1 + 0x118) = local_b4;
    }
    pfVar8 = local_98;
    dVar11 = (double)(local_bc - *(float *)(param_1 + 0x104));
    dVar12 = (double)(local_b4 - *(float *)(param_1 + 0x10c));
    pfVar9 = pfVar8;
    for (sVar7 = 0; sVar7 < 0x18; sVar7 = sVar7 + 2) {
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x100),sVar7 >> 1,&local_c0);
      if (local_c0 != 0) {
        _MoveTo__5ThingFfff((double)((float)(dVar11 * (double)*pfVar8) + *(float *)(param_1 + 0x104)
                                    ),(double)*(float *)puVar4,
                            (double)((float)(dVar12 * (double)pfVar9[1]) +
                                    *(float *)(param_1 + 0x10c)));
        _BuildCollisionBox__5ThingFv(local_c0);
      }
      pfVar8 = pfVar8 + 2;
      pfVar9 = pfVar9 + 2;
    }
    if (*(int *)(param_1 + 0x120) != 0) {
      fVar1 = *(float *)(param_1 + 0x104);
      if (local_bc <= fVar1) {
        dVar11 = -dVar11;
        fVar1 = local_bc;
      }
      if (local_b4 <= *(float *)(param_1 + 0x10c)) {
        dVar12 = -dVar12;
      }
      else {
        local_b4 = *(float *)(param_1 + 0x10c);
      }
      _MoveTo__5ThingFfff((double)(fVar1 + (float)((double)*(float *)(puVar4 + 0x1c) * dVar11)),
                          (double)*(float *)puVar4,
                          (double)(local_b4 + (float)((double)*(float *)(puVar4 + 0x1c) * dVar12)));
      _SetBLLnFUROffsets__5ThingF5RwV3d5RwV3d(*(undefined4 *)(param_1 + 0x120));
      _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0x120));
    }
  }
  if (param_2 == '\0') {
    _UnselectPieces__12UIPGSelectorFv(param_1);
    _ShowSelectionRect__12UIPGSelectorFv(param_1);
  }
  else {
    *(undefined1 *)(param_1 + 0xe8) = 0;
    _HideSelectionRect__12UIPGSelectorFv(param_1);
  }
  return;
}


// ==== .HideSelectionRect__12UIPGSelectorFv @ 10075660 ====

void .debug::_HideSelectionRect__12UIPGSelectorFv(int param_1)

{
  if (*(int *)(param_1 + 0x100) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x100),PTR_PTR_100aaea4,0);
  }
  if (*(int *)(param_1 + 0x120) != 0) {
    _SetVisible__5ThingFUc(*(int *)(param_1 + 0x120),0);
    _SetType__5ThingFs(*(undefined4 *)(param_1 + 0x120),0);
    _SetAlwaysInScene__5ThingFUc(*(undefined4 *)(param_1 + 0x120),0);
    _SetAlwaysChanges__5ThingFUc(*(undefined4 *)(param_1 + 0x120),0);
  }
  return;
}


// ==== .ShowHideRectSelectionPoint__12UIPGSelectorFll @ 10075730 ====

undefined8
.debug::_ShowHideRectSelectionPoint__12UIPGSelectorFll(ulonglong param_1,undefined1 param_2)

{
  if ((param_1 & 0xffffffff) != 0) {
    _SetVisible__5ThingFUc(param_1,param_2);
  }
  return 0;
}


// ==== .ShowSelectionRect__12UIPGSelectorFv @ 100757b0 ====

void .debug::_ShowSelectionRect__12UIPGSelectorFv(int param_1)

{
  if (*(int *)(param_1 + 0x100) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x100),PTR_PTR_100aaea4,1);
  }
  if (*(int *)(param_1 + 0x120) != 0) {
    _SetVisible__5ThingFUc(*(int *)(param_1 + 0x120),1);
    _SetType__5ThingFs(*(undefined4 *)(param_1 + 0x120),0x19);
    _SetAlwaysInScene__5ThingFUc(*(undefined4 *)(param_1 + 0x120),1);
    _SetAlwaysChanges__5ThingFUc(*(undefined4 *)(param_1 + 0x120),1);
  }
  return;
}


// ==== .MakeSelectionRectSensor__12UIPGSelectorFv @ 10075880 ====

void .debug::_MakeSelectionRectSensor__12UIPGSelectorFv(int param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  double dVar3;
  int local_30;
  undefined1 local_2c [44];
  
  puVar1 = PTR_DAT_100ab35c;
  if (*(int *)(param_1 + 0x120) == 0) {
    uVar2 = _GetMaker__4GameFv(DAT_100b7720);
    dVar3 = (double)*(float *)puVar1;
    _Make__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
              (dVar3,dVar3,dVar3,uVar2,param_1 + 0x120,&local_30,0xad,0x49);
    if (local_30 != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(local_30,*(undefined4 *)(param_1 + 0xc));
      _FollowTargetPosition__16FollowControllerFUc(local_30,0);
      _FollowTargetFacing__16FollowControllerFUc(local_30,0);
      dVar3 = (double)*(float *)puVar1;
      _SetFollowDistance__16FollowControllerFfff(dVar3,dVar3,dVar3,local_30);
    }
    if (*(int *)(param_1 + 0x120) != 0) {
      _SetVisible__5ThingFUc(*(int *)(param_1 + 0x120),0);
      _SetType__5ThingFs(*(undefined4 *)(param_1 + 0x120),0);
      dVar3 = (double)*(float *)(puVar1 + 0x24);
      _SetVector(dVar3,dVar3,dVar3,local_2c);
      _SetBLLnFUROffsets__5ThingF5RwV3d5RwV3d(*(undefined4 *)(param_1 + 0x120));
      _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0x120));
    }
  }
  return;
}


// ==== .CheckForAnotherSelection__12UIPGSelectorFP5Thing @ 10075a10 ====

void .debug::_CheckForAnotherSelection__12UIPGSelectorFP5Thing(int param_1,undefined8 param_2)

{
  if (*(char *)(param_1 + 0xf7) != '\0') {
    _SelectPiece__12UIPGSelectorFP11PieceSpriteUc(param_1,param_2,0);
  }
  return;
}


// ==== .DrawDebugInfo__12UIPGSelectorFP6Window @ 10075a90 ====

void .debug::_DrawDebugInfo__12UIPGSelectorFP6Window(void)

{
  return;
}


// ==== .CheckCommandMenu__12UIPGSelectorFUc @ 10075ad0 ====

ulonglong .debug::_CheckCommandMenu__12UIPGSelectorFUc(int param_1,char param_2)

{
  undefined *puVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  longlong lVar5;
  ulonglong uVar6;
  undefined **ppuVar7;
  short sVar9;
  char cVar12;
  undefined8 uVar8;
  short sVar10;
  undefined2 uVar11;
  longlong lVar13;
  short sVar14;
  ulonglong uVar15;
  short sVar16;
  double dVar17;
  undefined **local_6c;
  int local_40;
  int local_3c;
  int local_38 [14];
  
  uVar4 = DAT_100b7720;
  puVar1 = PTR_DAT_100ab35c;
  uVar6 = ZEXT48(&_toc);
  ppuVar7 = &_toc;
  uVar15 = 0;
  if (param_2 == '\0') {
    lVar13 = (longlong)*(short *)(param_1 + 0xdc) - (longlong)*(short *)(param_1 + 0x11c);
    lVar5 = (longlong)*(short *)(param_1 + 0xde) - (longlong)*(short *)(param_1 + 0x11e);
    uVar3 = (short)((ulonglong)lVar13 >> 0x10) >> 0xf;
    uVar2 = (short)((ulonglong)lVar5 >> 0x10) >> 0xf;
    if ((short)(((uVar2 ^ (ushort)lVar5) - uVar2) + ((uVar3 ^ (ushort)lVar13) - uVar3)) < 0xb) {
      lVar5 = (ulonglong)*(uint *)(param_1 + 0x130) - (ulonglong)DAT_100b8a5c;
      *(int *)(param_1 + 0x130) = (int)lVar5;
      if (lVar5 < 1) {
        *(undefined4 *)(param_1 + 0x130) = 0;
        uVar15 = 1;
      }
    }
    else if (*(char *)(param_1 + 0x124) != '\0') {
      uVar15 = .glue::PtInRect(*(undefined4 *)(param_1 + 0xdc),param_1 + 0x128);
      uVar6 = ZEXT48(local_6c);
    }
    ppuVar7 = (undefined **)uVar6;
    if ((uVar15 & 0xff) == 0) {
      *(undefined1 *)(param_1 + 0x124) = 0;
    }
    else if (*(char *)(param_1 + 0x124) == '\0') {
      cVar12 = _ValidateObjectID__FP9GDCObjects
                         (*(undefined4 *)(param_1 + 0xe0),*(undefined2 *)(param_1 + 0xf0));
      uVar4 = DAT_100b7720;
      ppuVar7 = (undefined **)uVar6;
      if (cVar12 == '\0') {
        *(undefined4 *)(param_1 + 0xe0) = 0;
      }
      else {
        uVar8 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xe0));
        sVar9 = _GetNumberOfCommands__13PowerGridGameFs(uVar4,uVar8);
        sVar14 = (short)uVar8;
        if ((sVar14 < 0x28) || (0x2c < sVar14)) {
          if ((sVar14 < 0x2d) || (0x31 < sVar14)) {
            *(undefined4 *)(param_1 + 0x148) = *(undefined4 *)(param_1 + 0x13c);
            *(undefined2 *)(param_1 + 0x146) = *(undefined2 *)(param_1 + 0x144);
          }
          else {
            *(undefined4 *)(param_1 + 0x148) = *(undefined4 *)(param_1 + 0x138);
            *(undefined2 *)(param_1 + 0x146) = *(undefined2 *)(param_1 + 0x142);
          }
        }
        else {
          *(undefined4 *)(param_1 + 0x148) = *(undefined4 *)(param_1 + 0x134);
          *(undefined2 *)(param_1 + 0x146) = *(undefined2 *)(param_1 + 0x140);
        }
        sVar10 = _GetCommandNumber__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xe0));
        sVar14 = *(short *)(param_1 + 0xde);
        *(short *)(param_1 + 0x12a) =
             sVar14 - (short)((int)(((longlong)*(short *)(param_1 + 0x146) & 0xffffffffU) >> 0x1f) +
                              (int)*(short *)(param_1 + 0x146) >> 1);
        sVar10 = *(short *)(param_1 + 0xdc) + (sVar10 + -1) * -0xe;
        *(short *)(param_1 + 0x12e) =
             sVar14 + (short)((int)(((longlong)*(short *)(param_1 + 0x146) & 0xffffffffU) >> 0x1f) +
                              (int)*(short *)(param_1 + 0x146) >> 1);
        sVar16 = 0;
        *(short *)(param_1 + 0x128) = sVar10 + -7;
        *(short *)(param_1 + 300) = sVar10 + -7;
        do {
          _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x148),sVar16,&local_3c);
          if (local_3c != 0) {
            _UseThing__5ThingFUc(local_3c,1);
            dVar17 = **(double **)((int)uVar6 + -0x7080);
            _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,(int)sVar14 ^ 0x80000000
                                                                ) - dVar17),
                                (double)(float)((double)CONCAT44(0x43300000,(int)sVar10 ^ 0x80000000
                                                                ) - dVar17),
                                (double)*(float *)(puVar1 + 0x28),local_3c);
            sVar16 = sVar16 + 1;
            sVar10 = sVar10 + 0xe;
            *(short *)(param_1 + 300) = *(short *)(param_1 + 300) + 0xe;
          }
        } while ((sVar16 <= sVar9) && (local_3c != 0));
        .glue::InsetRect(param_1 + 0x128,0xfffffffffffffffc,0xfffffffffffffff8);
        *(undefined2 *)(param_1 + 0x126) = 0xffff;
        *(undefined1 *)(param_1 + 0x124) = 1;
        ppuVar7 = local_6c;
      }
    }
    else {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
      sVar9 = FUN_100a3200(*(undefined4 *)(param_1 + 0x148),ppuVar7[-0x1d4c],
                           *(undefined4 *)(param_1 + 0xdc));
      if (sVar9 != -1) {
        sVar9 = sVar9 + 1;
      }
      sVar14 = *(short *)(param_1 + 0x126);
      ppuVar7 = local_6c;
      if (sVar14 != sVar9) {
        if (sVar14 != -1) {
          _Get__14Collection_gdcFlPl
                    (*(undefined4 *)(param_1 + 0x148),(longlong)sVar14 + -1,&local_40);
          if (local_40 != 0) {
            _SetBackColor__14TextBackgroundFsss(local_40,0x7700,0x7700,0x7700);
          }
        }
        if (sVar9 != -1) {
          _Get__14Collection_gdcFlPl
                    (*(undefined4 *)(param_1 + 0x148),(longlong)sVar9 + -1,&local_40);
          if (local_40 != 0) {
            _SetBackColor__14TextBackgroundFsss(local_40,0x4400,0,0);
          }
        }
        *(short *)(param_1 + 0x126) = sVar9;
        ppuVar7 = local_6c;
      }
    }
  }
  else if (*(char *)(param_1 + 0x124) != '\0') {
    ppuVar7 = &_toc;
    cVar12 = _ValidateObjectID__FP9GDCObjects
                       (*(undefined4 *)(param_1 + 0xe0),*(undefined2 *)(param_1 + 0xf0));
    if (cVar12 == '\0') {
      *(undefined4 *)(param_1 + 0xe0) = 0;
    }
    else {
      uVar8 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xe0));
      _SetCommandNumber__11PieceSpriteFs
                (*(undefined4 *)(param_1 + 0xe0),*(undefined2 *)(param_1 + 0x126));
      uVar11 = _GetCommand__13PowerGridGameFss(uVar4,uVar8,*(undefined2 *)(param_1 + 0x126));
      if (*(int *)(param_1 + 0xf8) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
        FUN_100a3200(*(int *)(param_1 + 0xf8),ppuVar7[-0x1d48]);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xf8),local_6c[-0x1d4a],uVar11);
        ppuVar7 = local_6c;
      }
    }
    *(undefined1 *)(param_1 + 0x124) = 0;
  }
  if ((*(char *)(param_1 + 0x124) == '\0') && (*(int *)(param_1 + 0x148) != 0)) {
    if (*(short *)(param_1 + 0x126) != -1) {
      _Get__14Collection_gdcFlPl
                (*(int *)(param_1 + 0x148),(longlong)*(short *)(param_1 + 0x126) + -1,local_38);
      if (local_38[0] != 0) {
        _SetBackColor__14TextBackgroundFsss(local_38[0],0x7700,0x7700,0x7700);
      }
    }
    puVar1 = ppuVar7[-0x1d4d];
    *(undefined2 *)(param_1 + 0x126) = 0xffff;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x148),puVar1,0);
    *(undefined4 *)(param_1 + 0x148) = 0;
  }
  return uVar15;
}


// ==== .MakeCommandMenu__12UIPGSelectorFv @ 10075fd0 ====

void .debug::_MakeCommandMenu__12UIPGSelectorFv(int param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  undefined1 local_20 [8];
  undefined1 local_18 [24];
  
  puVar1 = PTR_PTR_100aae9c;
  uVar2 = _GetTextFromResource__14TextBackgroundFsssPcP8RGBColorP8RGBColors
                    (100,200,0x12d,s_12345678_100b3d2d,local_20,local_18,0x11);
  *(undefined4 *)(param_1 + 0x134) = uVar2;
  uVar2 = _GetTextFromResource__14TextBackgroundFsssPcP8RGBColorP8RGBColors
                    (100,200,0x132,s_123456789012_100b3d36,local_20,local_18,0x11);
  *(undefined4 *)(param_1 + 0x138) = uVar2;
  uVar2 = _GetTextFromResource__14TextBackgroundFsssPcP8RGBColorP8RGBColors
                    (100,200,0x137,s_12345678901_100b3d43,local_20,local_18,0x11);
  *(undefined4 *)(param_1 + 0x13c) = uVar2;
  *(undefined2 *)(param_1 + 0x140) = 0x50;
  *(undefined2 *)(param_1 + 0x142) = 0x78;
  *(undefined2 *)(param_1 + 0x144) = 0x6e;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x134),puVar1,0);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x138),puVar1,0);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x13c),puVar1,0);
  *(undefined1 *)(param_1 + 0x124) = 0;
  return;
}


// ==== .ForceTarget__12UIPGSelectorFP5Thing @ 10076160 ====

void .debug::_ForceTarget__12UIPGSelectorFP5Thing(int param_1,int param_2)

{
  undefined2 uVar1;
  
  *(int *)(param_1 + 0xe0) = param_2;
  if (param_2 != 0) {
    uVar1 = _GetObjectID__9GDCObjectFv(*(undefined4 *)(param_1 + 0xe0));
    *(undefined2 *)(param_1 + 0xf0) = uVar1;
  }
  return;
}
