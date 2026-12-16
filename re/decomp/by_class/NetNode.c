// ==== .__ct__7NetNodeFv @ 100256a0 ====

int * .debug::___ct__7NetNodeFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = (int)(ppuVar1 + -0x924);
  *(undefined2 *)(param_1 + 1) = 0x7a;
  *(undefined1 *)(param_1 + 3) = 0;
  param_1[0x13] = -1;
  *(undefined2 *)(param_1 + 0x14) = 0xffff;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  *(undefined1 *)((int)param_1 + 0x53) = 0;
  *(undefined1 *)(param_1 + 0x15) = 0;
  *(undefined1 *)((int)param_1 + 0x55) = 0;
  *(undefined4 *)((int)param_1 + 0x56) = 0;
  return param_1;
}


// ==== .__dt__7NetNodeFv @ 10025730 ====

undefined4 * .debug::___dt__7NetNodeFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aff40;
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .BuildSelfNode__7NetNodeFPUcUc @ 100257c0 ====

undefined8 .debug::_BuildSelfNode__7NetNodeFPUcUc(int param_1,undefined8 param_2,undefined1 param_3)

{
  undefined **ppuVar1;
  int iVar2;
  byte local_110 [272];
  
  ppuVar1 = &_toc;
  _CopyPascalString(local_110);
  _CopyPascalString(param_1 + 0xc,local_110);
  if (ppuVar1[0x14ba] != (undefined *)0x0) {
    iVar2 = _GetSerialIndex__8GDCPrefsFv();
    *(int *)(param_1 + 0x4c) = iVar2 + 1;
  }
  *(undefined1 *)(param_1 + 0x52) = param_3;
  *(undefined1 *)(param_1 + 0x53) = 1;
  return 0;
}


// ==== .SendAddPlayer__7NetNodeFP7NetGameP13NetConnection @ 10025890 ====

undefined8 .debug::_SendAddPlayer__7NetNodeFP7NetGameP13NetConnection(void)

{
  return 0;
}


// ==== .InitFromStream__7NetNodeFPv @ 100258e0 ====

void .debug::_InitFromStream__7NetNodeFPv(int param_1,undefined4 *param_2)

{
  *(undefined4 *)(param_1 + 0x4c) = *param_2;
  *(undefined2 *)(param_1 + 0x50) = *(undefined2 *)(param_2 + 1);
  *(undefined1 *)(param_1 + 0x55) = *(undefined1 *)((int)param_2 + 0x47);
  *(undefined1 *)(param_1 + 0x52) = *(undefined1 *)((int)param_2 + 0x46);
  _CopyPascalString(param_1 + 0xc,(int)param_2 + 6);
  return;
}


// ==== .FindByPlayerNumber__7NetNodeFll @ 10025970 ====

uint .debug::_FindByPlayerNumber__7NetNodeFll(uint param_1,int param_2)

{
  return param_1 & ~(*(int *)(param_1 + 0x4c) - *(int *)(param_2 + 0x4c) |
                    *(int *)(param_2 + 0x4c) - *(int *)(param_1 + 0x4c)) >> 0x1f;
}


// ==== .SetPlayerOrder__7NetNodeFll @ 100259d0 ====

undefined8 .debug::_SetPlayerOrder__7NetNodeFll(int param_1,undefined8 param_2)

{
  int iVar1;
  
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
  iVar1 = FUN_100a3200(param_2,PTR_PTR_100aaaac);
  if (iVar1 != -1) {
    *(short *)(param_1 + 0x50) = (short)iVar1 + 1;
  }
  return 0;
}


// ==== .FindByPlayerOrder__7NetNodeFll @ 10025a60 ====

uint .debug::_FindByPlayerOrder__7NetNodeFll(uint param_1,int param_2)

{
  return param_1 & ~(*(short *)(param_1 + 0x50) - param_2 | param_2 - *(short *)(param_1 + 0x50)) >>
                   0x1f;
}


// ==== .CopyPlayerOrder__7NetNodeFP7NetNode @ 10025ab0 ====

void .debug::_CopyPlayerOrder__7NetNodeFP7NetNode(int param_1,int param_2)

{
  *(undefined2 *)(param_1 + 0x50) = *(undefined2 *)(param_2 + 0x50);
  return;
}


// ==== .IsMaster__7NetNodeFv @ 10025b00 ====

undefined1 .debug::_IsMaster__7NetNodeFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x52);
}


// ==== .SendAddPlayerNode__7NetNodeFll @ 10025b30 ====

undefined8 .debug::_SendAddPlayerNode__7NetNodeFll(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  uVar1 = _GetOutConnection__7NetGameFv(param_2);
  FUN_100a3200(param_1,param_2,uVar1);
  return 0;
}


// ==== .IsSameNode__7NetNodeFP7NetNode @ 10025bd0 ====

undefined8 .debug::_IsSameNode__7NetNodeFP7NetNode(int param_1,int param_2)

{
  char cVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if (param_2 != 0) {
    uVar2 = 1;
    cVar1 = .glue::EqualString(param_1 + 0xc,param_2 + 0xc,0,0);
    if (cVar1 == '\0') {
      uVar2 = 0;
    }
    else if (*(int *)(param_1 + 0x4c) != *(int *)(param_2 + 0x4c)) {
      uVar2 = 0;
    }
  }
  return uVar2;
}


// ==== .GetPlayerNumber__7NetNodeFv @ 10025c90 ====

undefined4 .debug::_GetPlayerNumber__7NetNodeFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x4c);
}


// ==== .GetPlayerOrder__7NetNodeFv @ 10025cd0 ====

undefined2 .debug::_GetPlayerOrder__7NetNodeFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x50);
}


// ==== .GetHandle__7NetNodeFPUc @ 10025d10 ====

void .debug::_GetHandle__7NetNodeFPUc(longlong param_1,undefined8 param_2)

{
  _CopyPascalString(param_2,param_1 + 0xc);
  return;
}


// ==== .GetNodeThing__7NetNodeFv @ 10025d70 ====

undefined4 .debug::_GetNodeThing__7NetNodeFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x56);
}


// ==== .SetNodeThing__7NetNodeFP5Thing @ 10025db0 ====

void .debug::_SetNodeThing__7NetNodeFP5Thing(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x56) = param_2;
  return;
}


// ==== .GetAccepted__7NetNodeFv @ 10025df0 ====

undefined1 .debug::_GetAccepted__7NetNodeFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x54);
}


// ==== .SetAccepted__7NetNodeFUc @ 10025e30 ====

void .debug::_SetAccepted__7NetNodeFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x54) = param_2;
  return;
}


// ==== .CheckNodeAccept__7NetNodeFll @ 10025e70 ====

undefined8 .debug::_CheckNodeAccept__7NetNodeFll(int param_1,undefined1 *param_2)

{
  if ((*(char *)(param_1 + 0x55) == '\0') && (*(char *)(param_1 + 0x54) == '\0')) {
    *param_2 = 0;
  }
  return 0;
}


// ==== .ClearNodeAccept__7NetNodeFll @ 10025ed0 ====

undefined8 .debug::_ClearNodeAccept__7NetNodeFll(int param_1)

{
  if (param_1 != 0) {
    *(undefined1 *)(param_1 + 0x54) = 0;
  }
  return 0;
}


// ==== .ClearNodeThing__7NetNodeFll @ 10025f20 ====

undefined8 .debug::_ClearNodeThing__7NetNodeFll(int param_1)

{
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 0x56) = 0;
  }
  return 0;
}


// ==== .FindFreeNode__7NetNodeFll @ 10025f70 ====

int .debug::_FindFreeNode__7NetNodeFll(int param_1)

{
  if ((*(int *)(param_1 + 0x56) == 0) && (*(char *)(param_1 + 0x55) == '\0')) {
    return param_1;
  }
  return 0;
}


// ==== .FindByNodeThing__7NetNodeFll @ 10025fc0 ====

uint .debug::_FindByNodeThing__7NetNodeFll(uint param_1,int param_2)

{
  return param_1 & ~(*(int *)(param_1 + 0x56) - param_2 | param_2 - *(int *)(param_1 + 0x56)) >>
                   0x1f;
}


// ==== .CountSkipped__7NetNodeFll @ 10026010 ====

undefined8 .debug::_CountSkipped__7NetNodeFll(int param_1,int *param_2)

{
  if ((param_1 != 0) && (*(char *)(param_1 + 0x55) != '\0')) {
    *param_2 = *param_2 + 1;
  }
  return 0;
}


// ==== .IsSkipped__7NetNodeFv @ 10026070 ====

undefined1 .debug::_IsSkipped__7NetNodeFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x55);
}


// ==== .SetSkipped__7NetNodeFUc @ 100260a0 ====

void .debug::_SetSkipped__7NetNodeFUc(int param_1,char param_2)

{
  *(char *)(param_1 + 0x55) = param_2;
  if (param_2 == '\0') {
    return;
  }
  *(undefined4 *)(param_1 + 0x4c) = 0xffffffff;
  return;
}


// ==== .SetMasterState__7NetNodeFUc @ 100260f0 ====

void .debug::_SetMasterState__7NetNodeFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x52) = param_2;
  return;
}


// ==== .FindSkipped__7NetNodeFll @ 10026130 ====

int .debug::_FindSkipped__7NetNodeFll(int param_1)

{
  if (*(char *)(param_1 + 0x55) == '\0') {
    return 0;
  }
  return param_1;
}


// ==== .MakeGameMask__7NetNodeFll @ 10026170 ====

undefined8 .debug::_MakeGameMask__7NetNodeFll(longlong param_1,byte *param_2)

{
  char cVar2;
  short sVar1;
  
  if ((param_1 != 0) && (cVar2 = _IsSkipped__7NetNodeFv(), cVar2 == '\0')) {
    sVar1 = _GetPlayerOrder__7NetNodeFv(param_1);
    *param_2 = *param_2 | (byte)(1 << ((int)sVar1 - 1U & 0x3f));
  }
  return 0;
}


// ==== .MakeSkippedMask__7NetNodeFll @ 10026210 ====

undefined8 .debug::_MakeSkippedMask__7NetNodeFll(longlong param_1,byte *param_2)

{
  char cVar2;
  short sVar1;
  
  if ((param_1 != 0) && (cVar2 = _IsSkipped__7NetNodeFv(), cVar2 != '\0')) {
    sVar1 = _GetPlayerOrder__7NetNodeFv(param_1);
    *param_2 = *param_2 | (byte)(1 << ((int)sVar1 - 1U & 0x3f));
  }
  return 0;
}
