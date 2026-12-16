// ==== .__ct__15AIPGController3Fv @ 10060c60 ====

int * .debug::___ct__15AIPGController3Fv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__15AIPGController2Fv();
  *param_1 = (int)(ppuVar1 + 0x1a0);
  _SetBoxSize__15AIPGController3Fs(param_1,4);
  return param_1;
}


// ==== .__dt__15AIPGController3Fv @ 10060ce0 ====

undefined4 * .debug::___dt__15AIPGController3Fv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2a50;
    ___dt__15AIPGController2Fv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetBoxSize__15AIPGController3Fs @ 10060d70 ====

void .debug::_SetBoxSize__15AIPGController3Fs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0xf4) = param_2;
  *(undefined2 *)(param_1 + 0xf6) = param_2;
  *(undefined2 *)(param_1 + 0xf8) = param_2;
  *(undefined2 *)(param_1 + 0xfa) = param_2;
  return;
}


// ==== .CannotBuildPost__15AIPGController3Fv @ 10060dc0 ====

void .debug::_CannotBuildPost__15AIPGController3Fv(int param_1)

{
  int iVar1;
  short sVar2;
  
  sVar2 = -1;
  if (2 < *(short *)(param_1 + 0xd6)) {
    iVar1 = param_1 + *(short *)(param_1 + 0xd6) * 2;
    sVar2 = *(short *)(iVar1 + 0xf2) - *(short *)(param_1 + 0xcc);
    *(short *)(iVar1 + 0xee) = sVar2;
  }
  *(undefined4 *)(param_1 + 0xc0) = *(undefined4 *)(param_1 + 0xec);
  *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(param_1 + 0xf0);
  *(undefined2 *)(param_1 + 0xcc) = 0;
  if (sVar2 == 0) {
    *(undefined2 *)(param_1 + 0xd6) = 0;
    return;
  }
  return;
}


// ==== .DoTurnLeft__15AIPGController3Fv @ 10060e50 ====

void .debug::_DoTurnLeft__15AIPGController3Fv(int param_1)

{
  _DoTurnLeft__15AIPGController2Fv();
  *(undefined2 *)(param_1 + 0xcc) = *(undefined2 *)(param_1 + *(short *)(param_1 + 0xd6) * 2 + 0xf2)
  ;
  return;
}


// ==== .DoTurnRight__15AIPGController3Fv @ 10060ed0 ====

void .debug::_DoTurnRight__15AIPGController3Fv(int param_1)

{
  _DoTurnRight__15AIPGController2Fv();
  *(undefined2 *)(param_1 + 0xcc) = *(undefined2 *)(param_1 + *(short *)(param_1 + 0xd6) * 2 + 0xf2)
  ;
  return;
}


// ==== .StartNewBox__15AIPGController3FP17PlayerPieceSpriteP5Thing @ 10060f50 ====

void .debug::_StartNewBox__15AIPGController3FP17PlayerPieceSpriteP5Thing(int param_1)

{
  _StartNewBox__15AIPGController2FP17PlayerPieceSpriteP5Thing();
  _SetBoxSize__15AIPGController3Fs(param_1,4);
  *(bool *)(param_1 + 0xde) = *(char *)(param_1 + 0xde) == '\0';
  return;
}
