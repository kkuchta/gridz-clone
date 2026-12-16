// ==== .__ct__6BufferFv @ 100471c0 ====

undefined4 * .debug::___ct__6BufferFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = ppuVar1 + -0x27c;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  *(undefined1 *)(param_1 + 8) = 0;
  return param_1;
}


// ==== .__dt__6BufferFv @ 10047240 ====

undefined4 * .debug::___dt__6BufferFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b19e0;
    if (param_1[3] != 0) {
      FUN_1009d7d0();
    }
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .InitBuffer__6BufferFUl @ 100472e0 ====

void .debug::_InitBuffer__6BufferFUl(int param_1,undefined8 param_2)

{
  int iVar1;
  undefined2 uVar2;
  uint local_3c;
  
  *(int *)(param_1 + 0x18) = (int)param_2;
  iVar1 = FUN_1009d790(param_2);
  *(int *)(param_1 + 0xc) = iVar1;
  if (iVar1 == 0) {
    uVar2 = .glue::MemError();
    _ErrorTerminate(uVar2,(ulonglong)local_3c - 0x9d8);
  }
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_1 + 0xc);
  *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(param_1 + 0xc);
  return;
}


// ==== .AddToBuffer__6BufferFPUcUl @ 10047380 ====

undefined8 .debug::_AddToBuffer__6BufferFPUcUl(int param_1,undefined8 param_2,int param_3)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (*(uint *)(param_1 + 0x18) < (uint)(*(int *)(param_1 + 0x1c) + param_3)) {
    uVar1 = 0xffffffffffffff94;
    _ErrorTerminate(0xffffffffffffff94,&DAT_100b1a15);
  }
  else {
    FUN_1009d960(*(undefined4 *)(param_1 + 0x10));
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + param_3;
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + param_3;
  }
  return uVar1;
}


// ==== .GetDataSize__6BufferFv @ 10047450 ====

undefined4 .debug::_GetDataSize__6BufferFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x1c);
}


// ==== .GetDataBuffer__6BufferFv @ 10047490 ====

undefined4 .debug::_GetDataBuffer__6BufferFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xc);
}


// ==== .IsRoom__6BufferFUl @ 100474d0 ====

ulonglong .debug::_IsRoom__6BufferFUl(int param_1,longlong param_2)

{
  ulonglong uVar1;
  
  uVar1 = (ulonglong)*(uint *)(param_1 + 0x1c) + param_2;
  return (((ulonglong)*(uint *)(param_1 + 0x18) | ~uVar1) -
          ((*(uint *)(param_1 + 0x18) - uVar1 & 0xffffffff) >> 1) & 0xffffffff) >> 0x1f;
}


// ==== .SetBufferID__6BufferFUc @ 10047520 ====

void .debug::_SetBufferID__6BufferFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x20) = param_2;
  return;
}


// ==== .GetBufferID__6BufferFv @ 10047560 ====

undefined1 .debug::_GetBufferID__6BufferFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x20);
}


// ==== .FindByBufferID__6BufferFll @ 100475a0 ====

int .debug::_FindByBufferID__6BufferFll(int param_1,char param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (*(char *)(param_1 + 0x20) == param_2) {
    iVar1 = param_1;
  }
  return iVar1;
}


// ==== .SetDataSize__6BufferFUl @ 100475f0 ====

void .debug::_SetDataSize__6BufferFUl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  return;
}


// ==== .ReadFromBuffer__6BufferFPUcUl @ 10047630 ====

undefined8 .debug::_ReadFromBuffer__6BufferFPUcUl(int param_1,undefined8 param_2,uint param_3)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if ((uint)((*(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x1c)) - *(int *)(param_1 + 0x14)) <
      param_3) {
    uVar1 = 0xffffffffffffffff;
  }
  else {
    FUN_1009d960(param_2,*(int *)(param_1 + 0x14));
    *(uint *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + param_3;
  }
  return uVar1;
}
