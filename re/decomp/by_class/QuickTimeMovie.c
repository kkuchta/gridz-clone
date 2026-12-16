// ==== .__ct__14QuickTimeMovieFv @ 10085d30 ====

int * .debug::___ct__14QuickTimeMovieFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__5ThingFv();
  *param_1 = (int)(ppuVar1 + 0xa38);
  *(undefined2 *)(param_1 + 1) = 0xb9;
  *(undefined4 *)((int)param_1 + 0xf2) = 0;
  *(undefined2 *)(param_1 + 0x4f) = 0xffff;
  *(undefined1 *)((int)param_1 + 0x13e) = 0;
  *(undefined1 *)((int)param_1 + 0x13f) = 0;
  param_1[0x50] = 0;
  param_1[0x51] = 0;
  return param_1;
}


// ==== .__dt__14QuickTimeMovieFv @ 10085dc0 ====

undefined4 * .debug::___dt__14QuickTimeMovieFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4cb0;
    _DisposeQuickTimeMovie__14QuickTimeMovieFv();
    ___dt__5ThingFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeMovieSpec__14QuickTimeMovieFPc @ 10085e60 ====

undefined8 .debug::_MakeMovieSpec__14QuickTimeMovieFPc(longlong param_1,char *param_2)

{
  short sVar1;
  undefined8 uVar2;
  undefined2 local_230 [2];
  undefined4 local_22c;
  int local_228 [4];
  undefined1 auStack_218 [256];
  char local_118 [280];
  
  uVar2 = 0;
  sVar1 = .glue::HGetVol(auStack_218,local_230,&local_22c);
  if (sVar1 == 0) {
    if (*param_2 != '\0') {
      _c2pstr(param_2);
      sVar1 = .glue::FSMakeFSSpec(local_230[0],local_22c,param_2,param_1 + 0xf6);
      if ((sVar1 != 0) && (.glue::GetIndString(local_118,1000,9), local_118[0] != '\0')) {
        _PL_strcat(local_118,param_2);
        sVar1 = .glue::FSMakeFSSpec(0,0,local_118,param_1 + 0xf6);
      }
      if (sVar1 == 0) {
        sVar1 = .glue::FSpGetFInfo(param_1 + 0xf6,local_228);
        if ((sVar1 == 0) && (local_228[0] == 0x4d6f6f56)) {
          uVar2 = 1;
        }
        else {
          _ErrorTerminate(sVar1,param_2);
        }
      }
      else {
        _ErrorTerminate(sVar1,param_2);
      }
      _p2cstr(param_2);
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== .InitQuickTime__14QuickTimeMovieFv @ 10086000 ====

void .debug::_InitQuickTime__14QuickTimeMovieFv(void)

{
  short sVar2;
  int iVar1;
  undefined1 auStack_20 [32];
  
  if (DAT_100b8ac1 == '\0') {
    sVar2 = .glue::Gestalt(0x7174696d,auStack_20);
    if (sVar2 == 0) {
      iVar1 = .glue::TempFreeMem();
      if ((0x7cfff < iVar1) && (sVar2 = .glue::EnterMovies(), sVar2 == 0)) {
        DAT_100b8ac1 = '\x01';
      }
    }
  }
  return;
}


// ==== .InitFromFile__14QuickTimeMovieFPcP13OpaqueGrafPtr @ 100860c0 ====

undefined8
.debug::_InitFromFile__14QuickTimeMovieFPcP13OpaqueGrafPtr
          (int param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar1;
  undefined8 uVar2;
  int local_5c;
  undefined1 uStack_30;
  undefined1 auStack_2f [7];
  short local_28;
  short local_26;
  short local_20;
  short local_1e;
  
  uVar2 = 0xffffffffffffffff;
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200();
  _InitQuickTime__14QuickTimeMovieFv();
  if (*(char *)(local_5c + 0x66f1) != '\0') {
    cVar1 = _MakeMovieSpec__14QuickTimeMovieFPc(param_1,param_2);
    if (cVar1 != '\0') {
      uVar2 = .glue::ResolveAliasFile(param_1 + 0xf6,1,&uStack_30,auStack_2f);
      if ((short)uVar2 == 0) {
        uVar2 = .glue::OpenMovieFile(param_1 + 0xf6,param_1 + 0x13c,0);
        if ((short)uVar2 == 0) {
          uVar2 = .glue::NewMovieFromFile(param_1 + 0xf2,*(undefined2 *)(param_1 + 0x13c),0,0,0,0);
          if ((short)uVar2 == 0) {
            .glue::GetMovieBox(*(undefined4 *)(param_1 + 0xf2),&local_28);
            .glue::OffsetRect(&local_28,-local_26,-local_28);
            *(int *)(param_1 + 0x140) = (int)param_3;
            .glue::GetPortBounds(param_3,&local_20);
            .glue::OffsetRect(&local_20,-local_1e,-local_20);
            .glue::SetMovieBox(*(undefined4 *)(param_1 + 0xf2),&local_20);
            .glue::SetMovieGWorld
                      (*(undefined4 *)(param_1 + 0xf2),*(undefined4 *)(param_1 + 0x140),0);
            .glue::GoToBeginningOfMovie(*(undefined4 *)(param_1 + 0xf2));
          }
          else {
            _DisposeQuickTimeMovie__14QuickTimeMovieFv(param_1);
          }
        }
        else {
          _DisposeQuickTimeMovie__14QuickTimeMovieFv(param_1);
        }
      }
      else {
        _DisposeQuickTimeMovie__14QuickTimeMovieFv(param_1);
      }
    }
  }
  return uVar2;
}


// ==== .DisposeQuickTimeMovie__14QuickTimeMovieFv @ 100862d0 ====

void .debug::_DisposeQuickTimeMovie__14QuickTimeMovieFv(int param_1)

{
  _StopQuickTimeMovie__14QuickTimeMovieFv();
  if (*(int *)(param_1 + 0xf2) != 0) {
    .glue::DisposeMovie();
    *(undefined4 *)(param_1 + 0xf2) = 0;
  }
  if (*(short *)(param_1 + 0x13c) != -1) {
    .glue::CloseMovieFile();
    *(undefined2 *)(param_1 + 0x13c) = 0xffff;
  }
  return;
}


// ==== .StartQuickTimeMovie__14QuickTimeMovieFv @ 10086380 ====

void .debug::_StartQuickTimeMovie__14QuickTimeMovieFv(int param_1)

{
  if (*(int *)(param_1 + 0xf2) != 0) {
    _BumpCursor();
    .glue::PrerollMovie(*(undefined4 *)(param_1 + 0xf2),0,0);
    _BumpCursor();
    .glue::SetMovieActive(*(undefined4 *)(param_1 + 0xf2),1);
    .glue::StartMovie(*(undefined4 *)(param_1 + 0xf2));
    _BumpCursor();
    *(undefined1 *)(param_1 + 0x13e) = 1;
  }
  return;
}


// ==== .StopQuickTimeMovie__14QuickTimeMovieFv @ 10086440 ====

void .debug::_StopQuickTimeMovie__14QuickTimeMovieFv(int param_1)

{
  undefined8 uVar1;
  
  if (*(int *)(param_1 + 0xf2) != 0) {
    uVar1 = .glue::GetMovieDuration();
    .glue::LoadMovieIntoRam(*(undefined4 *)(param_1 + 0xf2),0,uVar1,4);
  }
  *(undefined1 *)(param_1 + 0x13e) = 0;
  return;
}


// ==== .ZMoveBy__14QuickTimeMovieFUl @ 100864e0 ====

void .debug::_ZMoveBy__14QuickTimeMovieFUl(int param_1)

{
  if ((*(char *)(param_1 + 0x13e) != '\0') && (*(int *)(param_1 + 0xf2) != 0)) {
    .glue::MoviesTask(*(int *)(param_1 + 0xf2),0);
  }
  return;
}


// ==== .Project__14QuickTimeMovieFP6Camera @ 10086550 ====

void .debug::_Project__14QuickTimeMovieFP6Camera(int param_1)

{
  *(undefined4 *)(param_1 + 0x7c) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x80) = *(undefined4 *)(param_1 + 0x68);
  *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(param_1 + 0x6c);
  return;
}


// ==== .AddToScene__14QuickTimeMovieFP6Camera @ 100865b0 ====

void .debug::_AddToScene__14QuickTimeMovieFP6Camera(int param_1)

{
  char cVar1;
  
  if ((*(char *)(param_1 + 0x13e) != '\0') && (*(int *)(param_1 + 0xf2) != 0)) {
    .glue::MoviesTask(*(int *)(param_1 + 0xf2),0);
    if ((*(char *)(param_1 + 0x13f) != '\0') &&
       (cVar1 = .glue::IsMovieDone(*(undefined4 *)(param_1 + 0xf2)), cVar1 != '\0')) {
      .glue::GoToBeginningOfMovie(*(undefined4 *)(param_1 + 0xf2));
      .glue::StartMovie(*(undefined4 *)(param_1 + 0xf2));
    }
  }
  return;
}


// ==== .SetLoopMode__14QuickTimeMovieFUc @ 10086670 ====

void .debug::_SetLoopMode__14QuickTimeMovieFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x13f) = param_2;
  return;
}


// ==== .InitFromFile__14QuickTimeMovieFPcP9OffScreen @ 100866b0 ====

void .debug::_InitFromFile__14QuickTimeMovieFPcP9OffScreen
               (int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  
  *(int *)(param_1 + 0x144) = (int)param_3;
  uVar1 = _GetGrafPort__9OffScreenFv(param_3);
  _InitFromFile__14QuickTimeMovieFPcP13OpaqueGrafPtr(param_1,param_2,uVar1);
  return;
}
