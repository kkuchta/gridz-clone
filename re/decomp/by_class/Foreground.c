// ==== .__ct__10ForegroundFv @ 10092b40 ====

undefined4 * .debug::___ct__10ForegroundFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__10BackgroundFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1be0];
  *param_1 = ppuVar3 + 0xcf2;
  uVar1 = *puVar2;
  *(undefined2 *)(param_1 + 1) = 0x89;
  param_1[0x46] = uVar1;
  *(undefined2 *)(param_1 + 4) = 2;
  return param_1;
}


// ==== .__dt__10ForegroundFv @ 10092bc0 ====

undefined4 * .debug::___dt__10ForegroundFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5798;
    ___dt__10BackgroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Project__10ForegroundFP6Camera @ 10092c50 ====

void .debug::_Project__10ForegroundFP6Camera(int param_1,int param_2)

{
  *(undefined4 *)(param_1 + 0x70) = *(undefined4 *)(param_2 + 0x70);
  *(undefined4 *)(param_1 + 0x74) = *(undefined4 *)(param_2 + 0x74);
  *(undefined4 *)(param_1 + 0x78) = *(undefined4 *)(param_2 + 0x78);
  *(undefined4 *)(param_1 + 0x7c) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x80) = *(undefined4 *)(param_1 + 0x68);
  *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(param_1 + 0x6c);
  return;
}


// ==== .MakeObject__10ForegroundFP9WorldItem @ 10092cc0 ====

longlong .debug::_MakeObject__10ForegroundFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x11c);
  if (lVar1 != 0) {
    ___ct__10ForegroundFv();
  }
  return lVar1;
}


// ==== .DrawDebugInfo__10ForegroundFP6Window @ 10092d40 ====

void .debug::_DrawDebugInfo__10ForegroundFP6Window(int param_1,undefined8 param_2)

{
  _DrawDebugString__6WindowFPc(param_2,s_Foreground_Info__100b5818);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x114),s_Frame_100b5829);
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .AddToScene__10ForegroundFP6Camera @ 10092e00 ====

void .debug::_AddToScene__10ForegroundFP6Camera
               (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  ulonglong uVar2;
  int local_5c;
  
  if (*(int *)(param_1 + 0xf2) != 0) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
    uVar1 = FUN_100a3200(param_2);
    uVar2 = FUN_100a3200(uVar1,*(undefined2 *)(param_1 + 0xfc));
    *(int *)(param_1 + 0xf8) = (int)uVar2;
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
      FUN_100a3200((double)*(float *)(param_1 + 0x118),*(undefined4 *)(param_1 + 0xf2),uVar2,
                   *(undefined2 *)(param_1 + 0xf6),param_4,*(undefined2 *)(param_1 + 0x114),
                   *(undefined1 *)(param_1 + 0x116),*(undefined1 *)(param_1 + 0x117),
                   *(undefined2 *)(param_1 + 0x10a));
    }
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(*(undefined4 *)(local_5c + 0x5350),param_1,param_1 + 0x10c);
  }
  return;
}
