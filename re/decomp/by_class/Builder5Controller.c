// ==== .__ct__18Builder5ControllerFv @ 10069990 ====

int * .debug::___ct__18Builder5ControllerFv(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab298;
  ppuVar4 = &_toc;
  ___ct__21RobotWorkerControllerFv();
  uVar1 = *(undefined4 *)puVar3;
  *param_1 = (int)(ppuVar4 + 0x28f);
  iVar2 = *(int *)(puVar3 + 4);
  *(undefined4 *)((int)param_1 + 0x172) = uVar1;
  param_1[0x32] = iVar2;
  return param_1;
}


// ==== .__dt__18Builder5ControllerFv @ 10069a20 ====

undefined4 * .debug::___dt__18Builder5ControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2e0c;
    ___dt__21RobotWorkerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .TurnToBestDirection__18Builder5ControllerFP5Thing @ 10069ac0 ====

void .debug::_TurnToBestDirection__18Builder5ControllerFP5Thing
               (undefined8 param_1,undefined8 param_2)

{
  _CheckFlight__18Builder5ControllerFUc(param_1,0);
  _TurnToBestDirection__21RobotWorkerControllerFP5Thing(param_1,param_2);
  return;
}


// ==== .CheckFlight__18Builder5ControllerFUc @ 10069b60 ====

void .debug::_CheckFlight__18Builder5ControllerFUc(int param_1,char param_2)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  float local_30;
  float local_2c;
  float local_28;
  
  puVar3 = PTR_DAT_100ab298;
  ppuVar4 = &_toc;
  _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),&local_30);
  if ((param_2 != '\0') || (*(float *)(param_1 + 0x11a) < *(float *)(param_1 + 0xea))) {
    fVar2 = *(float *)(puVar3 + 8) *
            (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)ppuVar4[-0x1c4f]);
  }
  else if (*(float *)(param_1 + 0x11a) <= *(float *)(param_1 + 0xea)) {
    fVar2 = *(float *)(puVar3 + 4) *
            (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)ppuVar4[-0x1c4f]);
  }
  else {
    fVar2 = *(float *)(puVar3 + 0xc) *
            (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)ppuVar4[-0x1c4f]);
  }
  fVar1 = *(float *)puVar3;
  if (fVar1 != fVar2) {
    local_2c = local_2c + fVar2;
    if (fVar1 <= local_2c) {
      if (*(float *)(puVar3 + 0x10) < local_2c) {
        local_2c = *(float *)(puVar3 + 0x10);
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


// ==== .MakeObject__18Builder5ControllerFP9WorldItem @ 10069ce0 ====

longlong .debug::_MakeObject__18Builder5ControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x176);
  if (lVar1 != 0) {
    ___ct__18Builder5ControllerFv();
  }
  return lVar1;
}


// ==== .FindClearDirection__18Builder5ControllerFv @ 10069d60 ====

undefined8 .debug::_FindClearDirection__18Builder5ControllerFv(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = _FindClearDirection__21RobotWorkerControllerFv();
  _CheckFlight__18Builder5ControllerFUc(param_1,uVar1);
  return uVar1;
}
