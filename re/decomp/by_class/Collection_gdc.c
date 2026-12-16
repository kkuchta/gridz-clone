// ==== .__ct__14Collection_gdcFv @ 10046700 ====

int * .debug::___ct__14Collection_gdcFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = (int)(ppuVar1 + -0x29e);
  *(undefined2 *)(param_1 + 1) = 2;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 10;
  return param_1;
}


// ==== .__dt__14Collection_gdcFv @ 10046790 ====

undefined4 * .debug::___dt__14Collection_gdcFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b1958;
    if (param_1[5] != 0) {
      FUN_1009d7d0();
      param_1[5] = 0;
      param_1[3] = 0;
      param_1[4] = 0;
    }
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .ICollection__14Collection_gdcFl @ 10046850 ====

undefined8 .debug::_ICollection__14Collection_gdcFl(int param_1,ulonglong param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  longlong lVar3;
  uint local_3c;
  
  lVar3 = (param_2 & 0x3fffffff) << 2;
  uVar1 = FUN_1009d790(lVar3);
  *(int *)(param_1 + 0x14) = (int)uVar1;
  if ((uVar1 & 0xffffffff) == 0) {
    uVar2 = .glue::MemError();
    _ErrorTerminate((short)uVar2,(ulonglong)local_3c - 0xa38);
  }
  else {
    FUN_1009dc40(uVar1,0,lVar3);
    *(int *)(param_1 + 0xc) = (int)param_2;
    uVar2 = 0;
  }
  return uVar2;
}


// ==== .Add__14Collection_gdcFl @ 10046920 ====

short .debug::_Add__14Collection_gdcFl(int param_1,undefined4 param_2)

{
  int iVar1;
  short sVar2;
  
  sVar2 = 0;
  if (*(int *)(param_1 + 0xc) <= *(int *)(param_1 + 0x10)) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
    sVar2 = FUN_100a3200();
  }
  if (sVar2 == 0) {
    iVar1 = *(int *)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = iVar1 + 1;
    sVar2 = (short)iVar1;
    *(undefined4 *)(*(int *)(param_1 + 0x14) + iVar1 * 4) = param_2;
  }
  return sVar2;
}


// ==== .Expand__14Collection_gdcFv @ 100469d0 ====

undefined8 .debug::_Expand__14Collection_gdcFv(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined8 uVar3;
  
  uVar1 = *(uint *)(param_1 + 0xc);
  iVar2 = *(int *)(param_1 + 0x14);
  uVar3 = FUN_100a3200(param_1,(ulonglong)uVar1 + (ulonglong)*(uint *)(param_1 + 0x18));
  if (((short)uVar3 == 0) && (iVar2 != 0)) {
    .glue::BlockMove(iVar2,*(undefined4 *)(param_1 + 0x14),uVar1 << 2);
    FUN_1009d7d0(iVar2);
  }
  return uVar3;
}


// ==== .Replace__14Collection_gdcFll @ 10046aa0 ====

undefined8 .debug::_Replace__14Collection_gdcFll(int param_1,undefined4 param_2,int param_3)

{
  if ((param_3 < *(int *)(param_1 + 0x10)) && (-1 < param_3)) {
    *(undefined4 *)(*(int *)(param_1 + 0x14) + param_3 * 4) = param_2;
    return 0;
  }
  return 0xffffffffffffff94;
}


// ==== .Get__14Collection_gdcFlPl @ 10046b00 ====

undefined8 .debug::_Get__14Collection_gdcFlPl(int param_1,int param_2,undefined4 *param_3)

{
  if ((param_2 < *(int *)(param_1 + 0x10)) && (-1 < param_2)) {
    *param_3 = *(undefined4 *)(*(int *)(param_1 + 0x14) + param_2 * 4);
    return 0;
  }
  *param_3 = 0;
  return 0xffffffffffffff94;
}


// ==== .Remove__14Collection_gdcFl @ 10046b70 ====

undefined8 .debug::_Remove__14Collection_gdcFl(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  
  if ((*(int *)(param_1 + 0x10) <= param_2) || (param_2 < 0)) {
    return 0xffffffffffffff94;
  }
  param_2 = param_2 + 1;
  iVar2 = param_2 * 4;
  while( true ) {
    if (*(int *)(param_1 + 0x10) <= param_2) break;
    param_2 = param_2 + 1;
    puVar1 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar2);
    iVar2 = iVar2 + 4;
    puVar1[-1] = *puVar1;
  }
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
  return 0;
}


// ==== .Insert__14Collection_gdcFll @ 10046c00 ====

undefined8 .debug::_Insert__14Collection_gdcFll(int param_1,undefined4 param_2,ulonglong param_3)

{
  uint uVar1;
  ulonglong uVar2;
  undefined4 *puVar3;
  int iVar4;
  ulonglong uVar5;
  
  if ((*(int *)(param_1 + 0x10) <= (int)param_3) || ((int)param_3 < 0)) {
    return 0xffffffffffffff94;
  }
  if (*(int *)(param_1 + 0xc) <= *(int *)(param_1 + 0x10) + 1) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
    FUN_100a3200();
  }
  uVar1 = *(uint *)(param_1 + 0x10);
  iVar4 = uVar1 << 2;
  uVar2 = ((ulonglong)uVar1 + 1) - (param_3 + 1);
  if ((int)(param_3 + 1) <= (int)uVar1) {
    uVar5 = (uVar2 & 0xffffffff) >> 3;
    if (uVar5 != 0) {
      do {
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4);
        *puVar3 = puVar3[-1];
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4 + -4);
        *puVar3 = puVar3[-1];
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4 + -8);
        *puVar3 = puVar3[-1];
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4 + -0xc);
        *puVar3 = puVar3[-1];
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4 + -0x10);
        *puVar3 = puVar3[-1];
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4 + -0x14);
        *puVar3 = puVar3[-1];
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4 + -0x18);
        *puVar3 = puVar3[-1];
        puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4 + -0x1c);
        iVar4 = iVar4 + -0x20;
        *puVar3 = puVar3[-1];
        uVar5 = uVar5 - 1;
      } while (uVar5 != 0);
      uVar2 = uVar2 & 7;
      if (uVar2 == 0) goto LAB_10046d48;
    }
    do {
      puVar3 = (undefined4 *)(*(int *)(param_1 + 0x14) + iVar4);
      iVar4 = iVar4 + -4;
      *puVar3 = puVar3[-1];
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
LAB_10046d48:
  *(undefined4 *)(*(int *)(param_1 + 0x14) + (int)((param_3 & 0xffffffff) << 2)) = param_2;
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
  return 0;
}


// ==== .GetCurrentSize__14Collection_gdcFv @ 10046dc0 ====

undefined4 .debug::_GetCurrentSize__14Collection_gdcFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x10);
}


// ==== .Do__14Collection_gdcFPFll_sl @ 10046e00 ====

undefined8 .debug::_Do__14Collection_gdcFPFll_sl(int param_1,undefined8 param_2,undefined8 param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0;
  while( true ) {
    if (*(int *)(param_1 + 0x10) <= iVar2) {
      return 0;
    }
    sVar1 = FUN_100a3200(*(undefined4 *)(*(int *)(param_1 + 0x14) + iVar3),param_3);
    if (sVar1 != 0) break;
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + 1;
  }
  return 0xffffffffffffffff;
}


// ==== .Find__14Collection_gdcFPFll_ll @ 10046eb0 ====

void .debug::_Find__14Collection_gdcFPFll_ll(int param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar1 = 0;
  iVar3 = 0;
  while ((iVar2 < *(int *)(param_1 + 0x10) && (iVar1 == 0))) {
    iVar1 = FUN_100a3200(*(undefined4 *)(*(int *)(param_1 + 0x14) + iVar3),param_3);
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + 1;
  }
  return;
}


// ==== .FindIndex__14Collection_gdcFPFll_ll @ 10046f60 ====

longlong .debug::_FindIndex__14Collection_gdcFPFll_ll
                   (int param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  
  lVar2 = 0;
  iVar1 = 0;
  iVar3 = 0;
  while (((int)lVar2 < *(int *)(param_1 + 0x10) && (iVar1 == 0))) {
    iVar1 = FUN_100a3200(*(undefined4 *)(*(int *)(param_1 + 0x14) + iVar3),param_3);
    iVar3 = iVar3 + 4;
    lVar2 = lVar2 + 1;
  }
  if (iVar1 == 0) {
    lVar2 = -1;
  }
  else {
    lVar2 = lVar2 + -1;
  }
  return lVar2;
}


// ==== .Match__14Collection_gdcFll @ 10047030 ====

undefined8 .debug::_Match__14Collection_gdcFll(undefined8 param_1,int param_2)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if ((int)param_1 == param_2) {
    uVar1 = param_1;
  }
  return uVar1;
}


// ==== .Clear__14Collection_gdcFv @ 10047080 ====

void .debug::_Clear__14Collection_gdcFv(int param_1)

{
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}


// ==== .CreateCollection__14Collection_gdcFPP14Collection_gdcl @ 100470c0 ====

undefined8
.debug::_CreateCollection__14Collection_gdcFPP14Collection_gdcl(int *param_1,undefined8 param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  uint local_3c;
  
  uVar2 = 0;
  if (*param_1 == 0) {
    uVar1 = FUN_1009c350(0x1c);
    if (uVar1 != 0) {
      ___ct__14Collection_gdcFv();
    }
    *param_1 = (int)uVar1;
    if ((uVar1 & 0xffffffff) == 0) {
      uVar2 = .glue::MemError();
      _ErrorTerminate((short)uVar2,(ulonglong)local_3c - 0xa17);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      uVar2 = FUN_100a3200(uVar1,param_2);
    }
  }
  return uVar2;
}
