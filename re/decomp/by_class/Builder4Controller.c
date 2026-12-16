// ==== .__ct__18Builder4ControllerFv @ 10069590 ====

undefined4 * .debug::___ct__18Builder4ControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__21RobotWorkerControllerFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c50];
  *param_1 = ppuVar3 + 0x26c;
  uVar1 = *puVar2;
  *(undefined2 *)((int)param_1 + 0x172) = 0;
  param_1[0x5d] = 0;
  param_1[0x32] = uVar1;
  return param_1;
}


// ==== .__dt__18Builder4ControllerFv @ 10069620 ====

undefined4 * .debug::___dt__18Builder4ControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2d80;
    ___dt__21RobotWorkerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__18Builder4ControllerFP9WorldItem @ 100696c0 ====

longlong .debug::_MakeObject__18Builder4ControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x178);
  if (lVar1 != 0) {
    ___ct__18Builder4ControllerFv();
  }
  return lVar1;
}


// ==== .TurnToBestDirection__18Builder4ControllerFP5Thing @ 10069740 ====

void .debug::_TurnToBestDirection__18Builder4ControllerFP5Thing
               (undefined8 param_1,undefined8 param_2)

{
  _CheckFiring__18Builder4ControllerFv();
  _TurnToBestDirection__21RobotWorkerControllerFP5Thing(param_1,param_2);
  return;
}


// ==== .CheckFiring__18Builder4ControllerFv @ 100697d0 ====

void .debug::_CheckFiring__18Builder4ControllerFv(int param_1)

{
  float fVar1;
  undefined *puVar2;
  longlong lVar3;
  undefined **ppuVar4;
  ulonglong uVar5;
  
  puVar2 = PTR_DAT_100ab290;
  ppuVar4 = &_toc;
  uVar5 = 0;
  if (*(short *)(param_1 + 0x172) < 1) {
    lVar3 = (ulonglong)*(uint *)(param_1 + 0x174) - (ulonglong)DAT_100b8a5c;
    *(int *)(param_1 + 0x174) = (int)lVar3;
    if (lVar3 < 1) {
      if (0 < *(short *)(param_1 + 0xd2)) {
        if (*(float *)(param_1 + 0x11a) <= DAT_100b774c) {
          uVar5 = _FireBullet__12BulletSpriteFP5Thingf
                            ((double)*(float *)(puVar2 + 4),*(undefined4 *)(param_1 + 0xc));
          *(undefined2 *)(param_1 + 0x172) = 2;
          *(undefined4 *)(param_1 + 0x174) = 0x3c;
          if (ppuVar4[0x14d5] != (undefined *)0x0) {
            _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
                      (ppuVar4[0x14d5],0x698a,*(undefined4 *)(param_1 + 0xc));
          }
          goto LAB_100698a8;
        }
      }
      *(undefined4 *)(param_1 + 0x174) = 0;
    }
  }
  else {
    fVar1 = *(float *)(PTR_DAT_100ab290 + 4);
    *(short *)(param_1 + 0x172) = *(short *)(param_1 + 0x172) + -1;
    uVar5 = _FireBullet__12BulletSpriteFP5Thingf((double)fVar1,*(undefined4 *)(param_1 + 0xc));
  }
LAB_100698a8:
  if ((uVar5 & 0xffffffff) != 0) {
    _SetType__5ThingFs(uVar5,0x22);
  }
  return;
}


// ==== .FindClearDirection__18Builder4ControllerFv @ 10069910 ====

void .debug::_FindClearDirection__18Builder4ControllerFv(undefined8 param_1)

{
  _CheckFiring__18Builder4ControllerFv();
  _FindClearDirection__21RobotWorkerControllerFv(param_1);
  return;
}
