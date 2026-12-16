// ==== .__ct__21BoomerRobotControllerFv @ 1006ca20 ====

undefined4 * .debug::___ct__21BoomerRobotControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__23AttackerRobotControllerFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c44];
  *param_1 = ppuVar3 + 0x3a5;
  uVar1 = *puVar2;
  *(undefined4 *)((int)param_1 + 0x192) = 0;
  param_1[0x2f] = uVar1;
  *(undefined4 *)((int)param_1 + 0x196) = 0;
  *(undefined1 *)((int)param_1 + 0x19a) = 0;
  return param_1;
}


// ==== .__dt__21BoomerRobotControllerFv @ 1006cab0 ====

undefined4 * .debug::___dt__21BoomerRobotControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3264;
    if (*(int *)((int)param_1 + 0x192) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)((int)param_1 + 0x192),1);
      *(undefined4 *)((int)param_1 + 0x192) = 0;
    }
    ___dt__23AttackerRobotControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__21BoomerRobotControllerFP9WorldItem @ 1006cb80 ====

ulonglong .debug::_MakeObject__21BoomerRobotControllerFP9WorldItem(void)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  uVar1 = FUN_1009c350(0x19c);
  if (uVar1 != 0) {
    ___ct__21BoomerRobotControllerFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    if ((uVar2 & 0xffffffff) == 0) {
      if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(uVar1,1);
      }
      uVar1 = 0;
    }
    else {
      _SetTargetCollection__21BoomerRobotControllerFP14Collection_gdc(uVar1,uVar2);
    }
  }
  return uVar1;
}


// ==== .SetTargetCollection__21BoomerRobotControllerFP14Collection_gdc @ 1006cc70 ====

void .debug::_SetTargetCollection__21BoomerRobotControllerFP14Collection_gdc
               (int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x192) = param_2;
  return;
}


// ==== .PossibleTarget__21BoomerRobotControllerFP5Thing @ 1006ccd0 ====

void .debug::_PossibleTarget__21BoomerRobotControllerFP5Thing(int param_1,longlong param_2)

{
  short sVar1;
  short sVar2;
  
  if ((param_2 != 0) && (*(int *)(param_1 + 0xc) != 0)) {
    _PossibleTarget__23AttackerRobotControllerFP5Thing();
    sVar1 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
    sVar2 = _GetOwner__11PieceSpriteFv(param_2);
    if ((sVar2 != sVar1) && (*(int *)(param_1 + 0x192) != 0)) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(*(int *)(param_1 + 0x192),param_2);
    }
  }
  return;
}


// ==== .DoNormalMove__21BoomerRobotControllerFv @ 1006cdb0 ====

void .debug::_DoNormalMove__21BoomerRobotControllerFv(int param_1)

{
  longlong lVar1;
  undefined **ppuVar2;
  int iVar3;
  int local_3c;
  
  ppuVar2 = &_toc;
  _DoNormalMove__23AttackerRobotControllerFv();
  if (*(int *)(param_1 + 0x192) != 0) {
    lVar1 = (ulonglong)*(uint *)(param_1 + 0x196) - ZEXT48(ppuVar2[0x19a3]);
    *(int *)(param_1 + 0x196) = (int)lVar1;
    if (lVar1 < 1) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      iVar3 = FUN_100a3200();
      if ((*(char *)(param_1 + 0x19a) == '\0') && (iVar3 < 5)) {
        *(undefined4 *)(param_1 + 0x196) = 0;
      }
      else {
        _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
                  (*(undefined4 *)(local_3c + 0x5354),0x698c,*(undefined4 *)(param_1 + 0xc));
        _Spark__11TrailSpriteFP5Thing(*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x192),*(undefined4 *)(local_3c + -0x7590),
                     *(undefined4 *)(param_1 + 0xc));
        *(undefined4 *)(param_1 + 0x196) = 0x78;
      }
    }
    *(undefined1 *)(param_1 + 0x19a) = 0;
  }
  return;
}


// ==== .ShootAtPiece__21BoomerRobotControllerFll @ 1006ced0 ====

undefined8 .debug::_ShootAtPiece__21BoomerRobotControllerFll(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  
  ppuVar2 = &_toc;
  uVar4 = _AngleToTarget__5ThingFP5Thing(param_2,param_1);
  _FirePartInDirection__12BulletSpriteFP5Thingff
            ((double)*(float *)(ppuVar2[-0x1c44] + 4),uVar4,param_2);
  puVar1 = ppuVar2[0x14fd];
  if (puVar1 != (undefined *)0x0) {
    uVar4 = _GetObjectID__9GDCObjectFv(param_1);
    uVar3 = _GetObjectID__9GDCObjectFv(param_2);
    _SendShootAt__12GridzNetGameFss(puVar1,uVar3,uVar4);
  }
  return 0;
}


// ==== .DoBoom__21BoomerRobotControllerFv @ 1006cfc0 ====

void .debug::_DoBoom__21BoomerRobotControllerFv(int param_1)

{
  *(undefined1 *)(param_1 + 0x19a) = 1;
  return;
}


// ==== .PrivateChange__21BoomerRobotControllerFP5Thing @ 1006d000 ====

undefined8 .debug::_PrivateChange__21BoomerRobotControllerFP5Thing(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = _PrivateChange__23AttackerRobotControllerFP5Thing();
  if (*(int *)(param_1 + 0x192) != 0) {
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
  }
  return uVar1;
}
