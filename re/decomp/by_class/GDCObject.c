// ==== .__ct__9GDCObjectFv @ 100089e0 ====

undefined4 * .debug::___ct__9GDCObjectFv(undefined4 *param_1)

{
  *param_1 = &DAT_100aed4c;
  *(undefined2 *)(param_1 + 1) = 0;
  param_1[2] = 0x21544147;
  *(undefined2 *)((int)param_1 + 6) = DAT_100aed48;
  if (DAT_100b76b4 != 0) {
    FUN_100a3200(DAT_100b76b4,param_1,*(undefined2 *)((int)param_1 + 6));
  }
  DAT_100aed48 = _GetNextObjectID__9GDCObjectFss(0,DAT_100aed48);
  return param_1;
}


// ==== .__dt__9GDCObjectFv @ 10008ab0 ====

undefined4 * .debug::___dt__9GDCObjectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aed4c;
    if (DAT_100b76b4 != 0) {
      FUN_100a3200(DAT_100b76b4,*(undefined2 *)((int)param_1 + 6));
    }
    *(undefined2 *)((int)param_1 + 6) = 0xffff;
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .GetClassType__9GDCObjectFv @ 10008b60 ====

undefined2 .debug::_GetClassType__9GDCObjectFv(int param_1)

{
  return *(undefined2 *)(param_1 + 4);
}


// ==== .InitFromItem__9GDCObjectFP9WorldItem @ 10008ba0 ====

void .debug::_InitFromItem__9GDCObjectFP9WorldItem(void)

{
  return;
}


// ==== .GetObjectID__9GDCObjectFv @ 10008be0 ====

undefined2 .debug::_GetObjectID__9GDCObjectFv(int param_1)

{
  return *(undefined2 *)(param_1 + 6);
}


// ==== .SetTag__9GDCObjectFUl @ 10008c20 ====

void .debug::_SetTag__9GDCObjectFUl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 8) = param_2;
  return;
}


// ==== .FindByTag__9GDCObjectFll @ 10008c50 ====

int .debug::_FindByTag__9GDCObjectFll(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (*(int *)(param_1 + 8) == param_2) {
    iVar1 = param_1;
  }
  return iVar1;
}


// ==== .InitObjects__9GDCObjectFv @ 10008ca0 ====

void .debug::_InitObjects__9GDCObjectFv(void)

{
  _CreateCollection__17OrderedCollectionFPP17OrderedCollectionl(&DAT_100b76b4,0x10000);
  return;
}


// ==== .SetObjectIDMask__9GDCObjectFs @ 10008d00 ====

void .debug::_SetObjectIDMask__9GDCObjectFs(undefined2 param_1)

{
  DAT_100aed4a = param_1;
  return;
}


// ==== .SetObjectID__9GDCObjectFs @ 10008d40 ====

void .debug::_SetObjectID__9GDCObjectFs(int param_1,undefined2 param_2)

{
  undefined2 uVar1;
  
  uVar1 = *(undefined2 *)(param_1 + 6);
  *(undefined2 *)(param_1 + 6) = param_2;
  if (DAT_100b76b4 != 0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(DAT_100b76b4,uVar1);
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    FUN_100a3200(DAT_100b76b4,param_1,param_2);
  }
  return;
}


// ==== .GetNextObjectID__9GDCObjectFss @ 10008df0 ====

ushort .debug::_GetNextObjectID__9GDCObjectFss(ushort param_1,ushort param_2)

{
  bool bVar1;
  ushort unaff_r24;
  ushort uVar2;
  int local_30 [12];
  
  bVar1 = false;
  uVar2 = DAT_100aed4a;
  while (!bVar1) {
    param_2 = param_2 + 1;
    unaff_r24 = param_2 & DAT_100aed4a | param_1;
    bVar1 = true;
    if (DAT_100b76b4 != 0) {
      _Get__14Collection_gdcFlPl(DAT_100b76b4,unaff_r24,local_30);
      if (local_30[0] != 0) {
        uVar2 = uVar2 - 1;
        bVar1 = false;
        if ((short)uVar2 < 0) {
          _ErrorCodeAlert(DAT_100aed4a,&DAT_100aed60);
          _ErrorCodeAlert(param_2,&DAT_100aed77);
          _ErrorTerminate(unaff_r24,s_Current_Object_ID_No_Available_O_100aed78 + 0x11);
        }
      }
    }
  }
  return unaff_r24;
}


// ==== .GetObject__9GDCObjectFs @ 10008f10 ====

undefined4 .debug::_GetObject__9GDCObjectFs(undefined2 param_1)

{
  undefined1 local_10 [16];
  
  if (DAT_100b76b4 != 0) {
    _Get__14Collection_gdcFlPl(DAT_100b76b4,param_1,local_10);
  }
  return 0;
}
