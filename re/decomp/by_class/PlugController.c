// ==== .__ct__14PlugControllerFv @ 1007b900 ====

undefined4 * .debug::___ct__14PlugControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x826;
  *(undefined2 *)(param_1 + 1) = 0x32;
  *(undefined4 *)((int)param_1 + 0xa6) = 0;
  *(undefined4 *)((int)param_1 + 0xaa) = 0;
  return param_1;
}


// ==== .__dt__14PlugControllerFv @ 1007b980 ====

undefined4 * .debug::___dt__14PlugControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4468;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__14PlugControllerFP9WorldItem @ 1007ba10 ====

longlong .debug::_MakeObject__14PlugControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xae);
  if (lVar1 != 0) {
    ___ct__14PlugControllerFv();
  }
  return lVar1;
}


// ==== .PrivateChange__14PlugControllerFP5Thing @ 1007ba90 ====

undefined8 .debug::_PrivateChange__14PlugControllerFP5Thing(int param_1,longlong param_2)

{
  uint uVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined *puVar5;
  longlong lVar6;
  undefined8 uVar7;
  short sVar8;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_2c [4];
  float local_28;
  undefined1 auStack_20 [4];
  float local_1c;
  
  puVar5 = PTR_DAT_100ab3ac;
  ppuVar2 = &_toc;
  uVar7 = 0;
  if (param_2 == 0) {
    return 0;
  }
  if (*(short *)(param_1 + 0x3e) == 1000) {
    uVar7 = _PrivateChange__16FollowControllerFP5Thing();
  }
  else if (*(short *)(param_1 + 0x3e) == 0x3eb) {
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_2c);
    _World2Tile(auStack_2c,&local_30,&local_2e);
    if (ppuVar2[0x19bb] != (undefined *)0x0) {
      uVar3 = _GetTileOwner__5BoardFll(ppuVar2[0x19bb],local_30,local_2e);
      uVar4 = _GetOwner__11PieceSpriteFv(param_2);
      sVar8 = (short)uVar3;
      if (((sVar8 == (short)uVar4) || (sVar8 == 0)) || (sVar8 == 0xfe)) {
        _CheckState__10ControllerFs(param_1,0x83a);
        _CheckTarget__16FollowControllerFv(param_1);
        if (*(int *)(param_1 + 0x7e) != 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(*(int *)(param_1 + 0x7e),0x83a);
        }
      }
      else {
        puVar5 = ppuVar2[0x19a3] + *(int *)(param_1 + 0xaa);
        uVar1 = (int)puVar5 / 0x4b + ((int)puVar5 >> 0x1f);
        lVar6 = (longlong)(int)uVar1 + (ulonglong)(uVar1 >> 0x1f);
        *(undefined **)(param_1 + 0xaa) = puVar5 + (int)lVar6 * -0x4b;
        if (0 < lVar6) {
          _SuckEnergy__13PowerGridGameFssUl(ppuVar2[0x14d4],uVar3,uVar4);
        }
      }
    }
  }
  else {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    FUN_100a3200();
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_2c);
    if (local_28 <= *(float *)puVar5) {
      _CheckState__10ControllerFs(param_1,0x259);
    }
    _GetVelocity__5ThingFP5RwV3d(param_2,auStack_20);
    if (local_1c <= *(float *)puVar5) {
      _CheckState__10ControllerFs(param_1,0x261);
    }
  }
  _CheckTarget__16FollowControllerFv(param_1);
  if (*(int *)(param_1 + 0x7e) == 0) {
    uVar7 = 0;
    _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0xc),0);
  }
  return uVar7;
}


// ==== .DoStartArcUp__14PlugControllerFv @ 1007bcf0 ====

void .debug::_DoStartArcUp__14PlugControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
    _ImpetusTo__5ThingFfffUc
              ((double)*(float *)PTR_DAT_100ab3ac,(double)*(float *)(PTR_DAT_100ab3ac + 4),
               (double)*(float *)(PTR_DAT_100ab3ac + 8));
  }
  return;
}


// ==== .DoMethod__14PlugControllerFUlUl @ 1007bd70 ====

void .debug::_DoMethod__14PlugControllerFUlUl(undefined8 param_1,int param_2)

{
  if (param_2 == 0x53d) {
    _DoHitGround__14PlugControllerFv();
  }
  else if ((param_2 < 0x53d) && (0x53b < param_2)) {
    _DoStartArcUp__14PlugControllerFv();
  }
  else {
    _DoMethod__10ControllerFUlUl();
  }
  return;
}


// ==== .DoHitGround__14PlugControllerFv @ 1007be00 ====

void .debug::_DoHitGround__14PlugControllerFv(int param_1)

{
  undefined *puVar1;
  double dVar2;
  float local_20 [2];
  float local_18;
  
  puVar1 = PTR_DAT_100ab3ac;
  if (*(int *)(param_1 + 0xc) != 0) {
    dVar2 = (double)*(float *)PTR_DAT_100ab3ac;
    _ImpetusTo__5ThingFfffUc(dVar2,dVar2,dVar2);
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),local_20);
    _MoveTo__5ThingFfff((double)local_20[0],(double)*(float *)puVar1,(double)local_18,
                        *(undefined4 *)(param_1 + 0xc));
    *(undefined4 *)(param_1 + 0xaa) = 0;
  }
  return;
}


// ==== .DrawDebugInfo__14PlugControllerFP6Window @ 1007bec0 ====

void .debug::_DrawDebugInfo__14PlugControllerFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_13c;
  float local_120;
  float local_11c;
  float local_118;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Plug_Controller_Info__100b44b8);
  if (*(int **)(param_1 + 0x38) != (int *)0x0) {
    FUN_100a05e0(auStack_110,s__s____d_100b44ce,s_State_ID_100b44d6,
                 *(undefined2 *)(**(int **)(param_1 + 0x38) + 2));
    _DrawDebugString__6WindowFPc(param_2,auStack_110);
  }
  _CheckTarget__16FollowControllerFv(param_1);
  if (*(int *)(param_1 + 0x7e) != 0) {
    _GetPosition__5ThingFP5RwV3d(*(int *)(param_1 + 0x7e),&local_120);
    _DrawDebugString__6WindowFPc(param_2,s_Target_Info__100b44df);
    local_13c = (undefined4)((ulonglong)(double)local_120 >> 0x20);
    FUN_100a05e0(auStack_110,0x100b44ec,s_X_Position_100b44f8,local_13c,
                 (ulonglong)(double)local_120 & 0xffffffff);
    _DrawDebugString__6WindowFPc(param_2,auStack_110);
    local_13c = (undefined4)((ulonglong)(double)local_11c >> 0x20);
    FUN_100a05e0(auStack_110,0x100b44ec,s_Y_Position_100b4503,local_13c,
                 (ulonglong)(double)local_11c & 0xffffffff);
    _DrawDebugString__6WindowFPc(param_2,auStack_110);
    local_13c = (undefined4)((ulonglong)(double)local_118 >> 0x20);
    FUN_100a05e0(auStack_110,0x100b44ec,s_Z_Position_100b450e,local_13c,
                 (ulonglong)(double)local_118 & 0xffffffff);
    _DrawDebugString__6WindowFPc(param_2,auStack_110);
  }
  return;
}
