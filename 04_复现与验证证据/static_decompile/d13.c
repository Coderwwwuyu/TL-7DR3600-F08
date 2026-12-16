//========================================================
// FUNC getIptRuleNumByComment @ 0012ebd4 size=400
//========================================================

int getIptRuleNumByComment(int param_1,char *param_2,char *param_3,char *param_4)

{
  FILE *__stream;
  int iVar1;
  int iVar2;
  uint uVar3;
  char acStack_838 [31];
  undefined1 local_819;
  char local_818 [1024];
  char local_418 [1024];
  
  local_818[0] = '\0';
  local_818[1] = '\0';
  local_818[2] = '\0';
  local_818[3] = '\0';
  memset(local_818 + 4,0,0x3fc);
  local_418[0] = '\0';
  local_418[1] = '\0';
  local_418[2] = '\0';
  local_418[3] = '\0';
  memset(local_418 + 4,0,0x3fc);
  if ((((param_2 != (char *)0x0 && param_1 != 0) &&
       (param_4 != (char *)0x0 && param_3 != (char *)0x0)) && (*param_2 != '\0')) &&
     ((*param_3 != '\0' && (*param_4 != '\0')))) {
    snprintf(local_418,0x400,(char *)(DAT_0012ed64 + 0x12ec90),param_1,param_2,param_3,param_4);
    __stream = popen(local_418,(char *)(DAT_0012ed68 + 0x12eca4));
    if (__stream != (FILE *)0x0) {
      fread(local_818,1,0x400,__stream);
      pclose(__stream);
      if ((local_818[0] != '\0') && (iVar1 = atoi(local_818), 0 < iVar1)) {
        strncpy(acStack_838,(char *)(DAT_0012ed6c + 0x12ecfc),0x1f);
        local_819 = param_4 == (char *)0x0 || param_3 == (char *)0x0;
        logOutput(acStack_838,0x7d,8,1,DAT_0012ed70 + 0x12ed10,iVar1);
        iVar2 = dbgPrintfMaskCheck(8);
        if (iVar2 == 0) {
          return iVar1;
        }
        uVar3 = dbgPrintfLvlGet();
        if (1 < uVar3) {
          return iVar1;
        }
        printf((char *)(DAT_0012ed78 + 0x12ed60),DAT_0012ed74 + 0x12ed5c,0x7d,iVar1);
        return iVar1;
      }
    }
  }
  return -1;
}


//========================================================
// FUNC isIpsetExist @ 0012ee3c size=212
//========================================================

bool isIpsetExist(int param_1,char *param_2)

{
  FILE *__stream;
  char *__format;
  uint local_810;
  undefined1 auStack_80c [1020];
  char local_410 [1024];
  
  local_810 = 0;
  memset(auStack_80c,0,0x3fc);
  local_410[0] = '\0';
  local_410[1] = '\0';
  local_410[2] = '\0';
  local_410[3] = '\0';
  memset(local_410 + 4,0,0x3fc);
  if ((param_2 != (char *)0x0) && (*param_2 != '\0')) {
    if (param_1 == 1) {
      __format = (char *)(DAT_0012ef10 + 0x12eeb8);
    }
    else {
      __format = (char *)((int)&DAT_0012ef10 + DAT_0012ef18);
    }
    snprintf(local_410,0x400,__format,param_2);
    __stream = popen(local_410,(char *)(DAT_0012ef14 + 0x12eed0));
    if (__stream != (FILE *)0x0) {
      fread(&local_810,1,0x400,__stream);
      pclose(__stream);
      return (local_810 & 0xff) != 0;
    }
  }
  return false;
}


//========================================================
// FUNC covertFiles @ 0014c730 size=1572
//========================================================

/* WARNING: Type propagation algorithm not settling */

undefined4 covertFiles(int param_1,char *param_2)

{
  FILE *pFVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  size_t sVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  int iVar14;
  void *__ptr;
  char *pcVar15;
  char acStack_148 [31];
  undefined1 local_129;
  char local_128 [64];
  char local_e8 [64];
  char local_a8 [132];
  
  local_128[0] = '\0';
  local_128[1] = '\0';
  local_128[2] = '\0';
  local_128[3] = '\0';
  memset(local_128 + 4,0,0x3c);
  local_e8[0] = '\0';
  local_e8[1] = '\0';
  local_e8[2] = '\0';
  local_e8[3] = '\0';
  memset(local_e8 + 4,0,0x3c);
  local_a8[0] = '\0';
  local_a8[1] = '\0';
  local_a8[2] = '\0';
  local_a8[3] = '\0';
  memset(local_a8 + 4,0,0x7c);
  pcVar3 = (char *)(uint)(param_2 == (char *)0x0 || param_1 == 0);
  iVar14 = DAT_0014cd54 + 0x14c7a0;
  if (param_2 == (char *)0x0 || param_1 == 0) {
    return 0xffffffff;
  }
  snprintf(local_128,0x40,(char *)(DAT_0014cd58 + 0x14c7b8),param_2);
  snprintf(local_e8,0x40,(char *)(DAT_0014cd5c + 0x14c7d4),param_2);
  iVar9 = DAT_0014cd64;
  snprintf(local_a8,0x80,(char *)(DAT_0014cd60 + 0x14c7ec),local_128);
  pcVar15 = (char *)(iVar9 + 0x14c800);
  system(local_a8);
  pFVar1 = fopen(local_128,pcVar15);
  puVar13 = *(undefined4 **)(iVar14 + DAT_0014cd68);
  *puVar13 = pFVar1;
  if (pFVar1 == (FILE *)0x0) {
    strncpy(acStack_148,(char *)(DAT_0014cd6c + 0x14c83c),0x1f);
    local_129 = 0;
    logOutput(acStack_148,0x81,8,5,DAT_0014cd70 + 0x14c85c);
    iVar14 = dbgPrintfMaskCheck(8);
    if (iVar14 != 0) {
      dbgPrintfLvlGet();
    }
    printf((char *)(DAT_0014cd78 + 0x14c894),DAT_0014cd74 + 0x14c890,0x81);
    return 0xffffffff;
  }
  pFVar1 = fopen(param_2,pcVar15);
  puVar12 = *(undefined4 **)(iVar14 + DAT_0014cd7c);
  *puVar12 = pFVar1;
  if (pFVar1 == (FILE *)0x0) {
    strncpy(acStack_148,(char *)(DAT_0014cd80 + 0x14c8d4),0x1f);
    local_129 = 0;
    logOutput(acStack_148,0x89,8,5,DAT_0014cd84 + 0x14c8f4);
    iVar14 = dbgPrintfMaskCheck(8);
    if (iVar14 != 0) {
      dbgPrintfLvlGet();
    }
    printf((char *)(DAT_0014cd8c + 0x14c92c),DAT_0014cd88 + 0x14c928,0x89);
LAB_0014c92c:
    pFVar1 = (FILE *)*puVar13;
  }
  else {
    pFVar1 = fopen(local_e8,pcVar15);
    puVar8 = *(undefined4 **)(iVar14 + DAT_0014cd90);
    *puVar8 = pFVar1;
    if (pFVar1 == (FILE *)0x0) {
      strncpy(acStack_148,(char *)(DAT_0014cd94 + 0x14c970),0x1f);
      local_129 = 0;
      logOutput(acStack_148,0x92,8,5,DAT_0014cd98 + 0x14c984);
      iVar14 = dbgPrintfMaskCheck(8);
      if (iVar14 != 0) {
        dbgPrintfLvlGet();
      }
      printf((char *)(DAT_0014cda0 + 0x14c9c4),DAT_0014cd9c + 0x14c9c0,0x92);
      pFVar1 = (FILE *)*puVar13;
    }
    else {
      parseJsonFile(param_1);
      fclose((FILE *)*puVar13);
      pFVar1 = fopen(local_128,(char *)(DAT_0014cda4 + 0x14c9f8));
      *puVar13 = pFVar1;
      if (pFVar1 != (FILE *)0x0) {
        iVar14 = list_new();
        pcVar15 = (char *)(DAT_0014cdb8 + 0x14ca9c);
        iVar9 = DAT_0014cdbc + 0x14caa8;
        while( true ) {
          iVar2 = feof((FILE *)*puVar13);
          if (iVar2 != 0) {
            if (pcVar3 != (char *)0x0) {
              free(pcVar3);
            }
            list_destroy(iVar14);
            fclose((FILE *)*puVar13);
            fclose((FILE *)*puVar12);
            fclose((FILE *)*puVar8);
            snprintf(local_a8,0x80,(char *)(DAT_0014cdc0 + 0x14cb00),local_128);
            system(local_a8);
            return 0;
          }
          pcVar3 = malloc(0x8000);
          if (pcVar3 == (char *)0x0) break;
          memset(pcVar3,0,0x8000);
          fgets(pcVar3,0x8000,(FILE *)*puVar13);
          if (pcVar3[0x7ffe] != '\0') {
            strncpy(acStack_148,pcVar15,0x1f);
            local_129 = 0;
            logOutput(acStack_148,0xb7,8,5,DAT_0014cdc4 + 0x14cb90);
            iVar2 = dbgPrintfMaskCheck(8);
            if (iVar2 != 0) {
              dbgPrintfLvlGet();
            }
            printf((char *)(DAT_0014cdcc + 0x14cbd0),DAT_0014cdc8 + 0x14cbcc,0xb7);
          }
          if (*pcVar3 == '\r' || *pcVar3 == '\n') {
            free(pcVar3);
            if (*(int *)(iVar14 + 8) == 1) {
              uVar4 = list_iterator_new(iVar14,0);
              iVar2 = list_iterator_next();
              list_iterator_destroy(uVar4);
              __ptr = *(void **)(iVar2 + 8);
              writeString(__ptr,*puVar12);
              free(__ptr);
            }
            else {
              uVar4 = list_iterator_new(iVar14,0);
              iVar10 = DAT_0014cdd0 + 0x14cc58;
              iVar11 = DAT_0014cdd4 + 0x14cc64;
              iVar2 = 0;
              while (iVar5 = list_iterator_next(uVar4), iVar5 != 0) {
                pcVar3 = *(char **)(iVar5 + 8);
                iVar2 = iVar2 + 1;
                sVar6 = strlen(pcVar3);
                if (*(int *)(iVar14 + 8) == iVar2) {
                  writeStringWithLength(pcVar3,sVar6 - 2,*puVar12);
                  writeString(iVar9,*puVar12);
                  writeInt(0,*puVar12);
                  uVar7 = *puVar12;
                  iVar5 = iVar10;
                }
                else {
                  writeStringWithLength(pcVar3,sVar6 - 2,*puVar12);
                  writeString(iVar11,*puVar12);
                  writeInt(0,*puVar12);
                  writeString(DAT_0014cdd8 + 0x14ccd4,*puVar12);
                  writeInt(iVar2,*puVar12);
                  writeString(DAT_0014cddc + 0x14ccf0,*puVar12);
                  writeInt(0,*puVar12);
                  uVar7 = *puVar12;
                  iVar5 = DAT_0014cde0 + 0x14cd0c;
                }
                writeString(iVar5,uVar7);
                free(pcVar3);
              }
              list_iterator_destroy(uVar4);
            }
            list_destroy(iVar14);
            iVar14 = list_new();
            pcVar3 = (char *)0x0;
          }
          else {
            uVar4 = list_node_new();
            list_rpush(iVar14,uVar4);
          }
        }
        fclose((FILE *)*puVar8);
        fclose((FILE *)*puVar12);
        goto LAB_0014c92c;
      }
      strncpy(acStack_148,(char *)(DAT_0014cda8 + 0x14ca1c),0x1f);
      local_129 = 0;
      logOutput(acStack_148,0x9f,8,5,DAT_0014cdac + 0x14ca30,local_128);
      iVar14 = dbgPrintfMaskCheck(8);
      if (iVar14 != 0) {
        dbgPrintfLvlGet();
      }
      printf((char *)(DAT_0014cdb4 + 0x14ca78),DAT_0014cdb0 + 0x14ca74,0x9f,local_128);
      pFVar1 = (FILE *)*puVar8;
    }
    fclose(pFVar1);
    pFVar1 = (FILE *)*puVar12;
  }
  fclose(pFVar1);
  return 0xffffffff;
}


//========================================================
// FUNC optimizeOneFile @ 001546e0 size=1340
//========================================================

undefined4 optimizeOneFile(char *param_1,char *param_2)

{
  char cVar1;
  FILE *__stream;
  int iVar2;
  char *pcVar3;
  int iVar4;
  FILE *__s;
  size_t __n;
  uint uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  int iVar8;
  char cVar9;
  undefined4 *puVar10;
  int iVar11;
  int *piVar12;
  int local_8c8;
  undefined1 auStack_8c4 [27];
  char local_8a9;
  char acStack_8a8 [128];
  char local_828 [2047];
  char local_29;
  
  local_828[0] = '\0';
  local_828[1] = '\0';
  local_828[2] = '\0';
  local_828[3] = '\0';
  memset(local_828 + 4,0,DAT_00154c1c);
  iVar8 = DAT_00154c20 + 0x15471c;
  if (param_2 != (char *)0x0 && param_1 != (char *)0x0) {
    sprintf(acStack_8a8,(char *)(DAT_00154c24 + 0x154730),param_2);
    system(acStack_8a8);
    __stream = fopen(param_1,(char *)(DAT_00154c28 + 0x15474c));
    if (__stream == (FILE *)0x0) {
      strncpy((char *)&local_8c8,(char *)(DAT_00154c48 + 0x154830),0x1f);
      local_8a9 = 0;
      logOutput(&local_8c8,DAT_00154c50,8,5,DAT_00154c4c + 0x154844,param_1);
      iVar8 = dbgPrintfMaskCheck(8);
      if (iVar8 != 0) {
        dbgPrintfLvlGet();
      }
      printf((char *)(DAT_00154c58 + 0x15488c),DAT_00154c54 + 0x154888,DAT_00154c50,param_1);
    }
    else {
      iVar11 = DAT_00154c2c + 0x154764;
      while (iVar2 = feof(__stream), iVar2 == 0) {
        fgets(local_828,0x800,__stream);
        iVar4 = nStrstr(local_828,0x800,iVar11);
        if ((iVar4 != 0) && (*(char *)(iVar4 + 4) != '\0')) {
          local_8c8 = iVar2;
          memset(auStack_8c4,0,0xb);
          iVar2 = nStrstr(iVar4,0x800 - (iVar4 - (int)local_828),DAT_00154c5c + 0x1548fc);
          strncpy((char *)&local_8c8,(char *)(iVar4 + 4),(iVar2 - iVar4) - 4);
          iVar2 = atoi((char *)&local_8c8);
          piVar12 = *(int **)(iVar8 + DAT_00154c30);
          if (*piVar12 < iVar2) {
            iVar2 = atoi((char *)&local_8c8);
            *piVar12 = iVar2;
          }
        }
      }
      **(int **)(iVar8 + DAT_00154c30) = **(int **)(iVar8 + DAT_00154c30) + 1;
      iVar11 = fseek(__stream,0,0);
      if (iVar11 == 0) {
        __s = fopen(param_2,(char *)(DAT_00154c60 + 0x154954));
        if (__s != (FILE *)0x0) {
          cVar9 = '\0';
          do {
            iVar11 = feof(__stream);
            if (iVar11 != 0) {
              fclose(__stream);
              pcVar3 = (char *)(DAT_00154c7c + 0x154a68);
              fclose(__s);
              strncpy((char *)&local_8c8,pcVar3,0x1f);
              local_8a9 = 0;
              puVar10 = *(undefined4 **)(iVar8 + DAT_00154c78);
              puVar7 = *(undefined4 **)(iVar8 + DAT_00154c84);
              logOutput(&local_8c8,DAT_00154c80,8,1,DAT_00154c88 + 0x154ab8,*puVar7,*puVar10);
              iVar8 = dbgPrintfMaskCheck(8);
              if (iVar8 == 0) {
                return 0;
              }
              uVar5 = dbgPrintfLvlGet();
              if (1 < uVar5) {
                return 0;
              }
              printf((char *)(DAT_00154c8c + 0x154afc),pcVar3,DAT_00154c80,*puVar7,*puVar10);
              return 0;
            }
            fgets(local_828,0x800,__stream);
            __n = strlen(local_828);
            cVar1 = local_29;
            if (cVar9 == '\x01') {
              **(int **)(iVar8 + DAT_00154c78) = **(int **)(iVar8 + DAT_00154c78) + 1;
              fwrite(local_828,1,__n,__s);
              cVar9 = local_29;
              if (local_29 != '\0') {
                cVar9 = '\x01';
              }
            }
            else {
              piVar12 = *(int **)(iVar8 + DAT_00154c90);
              *piVar12 = *piVar12 + 1;
              if (local_29 == '\0') {
                iVar11 = isNeedToBeOptimized(local_828,__n);
                if (iVar11 == 1) {
                  iVar11 = processOneRealRule(local_828,__n,__s);
                  if (iVar11 == 2) {
                    strncpy((char *)&local_8c8,(char *)(DAT_00154c94 + 0x154b88),0x1f);
                    local_8a9 = cVar1;
                    logOutput(&local_8c8,DAT_00154c9c,8,5,DAT_00154c98 + 0x154ba8,local_828,*piVar12
                             );
                    iVar8 = dbgPrintfMaskCheck(8);
                    if (iVar8 != 0) {
                      dbgPrintfLvlGet();
                    }
                    printf((char *)(DAT_00154ca4 + 0x154bf4),DAT_00154ca0 + 0x154bec,DAT_00154c9c,
                           local_828,*piVar12);
                    fclose(__stream);
                    goto LAB_00154814;
                  }
                }
                else {
                  fwrite(local_828,1,__n,__s);
                }
              }
              else {
                fwrite(local_828,1,__n,__s);
                cVar9 = '\x01';
              }
            }
            memset(local_828,0,0x800);
          } while( true );
        }
        strncpy((char *)&local_8c8,(char *)(DAT_00154c64 + 0x154978),0x1f);
        local_8a9 = '\0';
        logOutput(&local_8c8,DAT_00154c6c,8,5,DAT_00154c68 + 0x15498c,param_2);
        iVar8 = dbgPrintfMaskCheck(8);
        if (iVar8 != 0) {
          dbgPrintfLvlGet();
        }
        iVar8 = DAT_00154c70 + 0x1549d0;
        pcVar3 = (char *)(DAT_00154c74 + 0x1549d4);
        uVar6 = DAT_00154c6c;
      }
      else {
        strncpy((char *)&local_8c8,(char *)(DAT_00154c34 + 0x1547b0),0x1f);
        local_8a9 = '\0';
        logOutput(&local_8c8,DAT_00154c3c,8,5,DAT_00154c38 + 0x1547cc,param_1);
        iVar8 = dbgPrintfMaskCheck(8);
        if (iVar8 != 0) {
          dbgPrintfLvlGet();
        }
        iVar8 = DAT_00154c40 + 0x15480c;
        pcVar3 = (char *)(DAT_00154c44 + 0x154810);
        uVar6 = DAT_00154c3c;
        param_2 = param_1;
      }
      printf(pcVar3,iVar8,uVar6,param_2);
      __s = __stream;
LAB_00154814:
      fclose(__s);
    }
  }
  return 0xffffffff;
}


//========================================================
// FUNC gameAccelPluginGetRunningContainer @ 002383e4 size=696
//========================================================

undefined4 gameAccelPluginGetRunningContainer(void *param_1,size_t param_2)

{
  FILE *__stream;
  uint uVar1;
  char *pcVar2;
  size_t sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char *__s1;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  void *__src;
  int iVar12;
  undefined1 auStack_448 [31];
  undefined1 local_429;
  undefined4 local_428;
  undefined1 auStack_424 [1024];
  
  iVar11 = 0;
  local_428 = 0;
  memset(auStack_424,0,0x3fc);
  if (param_1 != (void *)0x0) {
    memset(param_1,0,param_2);
    __stream = popen((char *)(DAT_002386a0 + 0x238450),(char *)(DAT_0023869c + 0x23844c));
    if (__stream == (FILE *)0x0) {
      __src = (void *)(DAT_002386a4 + 0x238468);
      memcpy(auStack_448,__src,0x1f);
      local_429 = 0;
      logOutput(auStack_448,0x84,0x59,1,DAT_002386a8 + 0x238484);
      iVar11 = dbgPrintfMaskCheck(0x59);
      if (iVar11 == 0) {
        return 0xffffffff;
      }
      uVar1 = dbgPrintfLvlGet();
      if (1 < uVar1) {
        return 0xffffffff;
      }
      uVar9 = 0x84;
      pcVar2 = (char *)(DAT_002386ac + 0x2384c8);
    }
    else {
      sVar3 = fread(&local_428,1,0x400,__stream);
      if (sVar3 == 0) {
        pclose(__stream);
        return 0xffffffff;
      }
      pclose(__stream);
      iVar4 = jsonObjectFromString(&local_428);
      if (iVar4 != 0) {
        iVar5 = jsonObjectObjectGet(iVar4,DAT_002386bc + 0x238588);
        if (iVar5 != 0) {
          iVar6 = jsonObjectIsArray();
          if (iVar6 == 1) {
            iVar6 = jsonObjectArrayLength(iVar5);
            iVar10 = DAT_002386c0 + 0x2385c8;
            pcVar2 = (char *)(DAT_002386c8 + 0x2385d8);
            iVar12 = DAT_002386c4 + 0x2385e0;
            while ((iVar11 < iVar6 && (iVar7 = jsonObjectArrayGetIdx(iVar5,iVar11), iVar7 != 0))) {
              __s1 = (char *)jsonObjectGetString(iVar7,iVar10);
              if ((__s1 != (char *)0x0) &&
                 ((iVar8 = strcmp(__s1,pcVar2), iVar8 == 0 &&
                  (iVar7 = jsonObjectGetString(iVar7,iVar12), iVar7 != 0)))) {
                safe_strncpy(param_1,iVar7,param_2);
                uVar9 = 1;
                goto LAB_00238594;
              }
              iVar11 = iVar11 + 1;
            }
          }
          else {
            pcVar2 = (char *)jsonObjectGetString(iVar5,DAT_002386cc + 0x238658);
            if (((pcVar2 != (char *)0x0) &&
                (iVar11 = strcmp(pcVar2,(char *)(DAT_002386d0 + 0x23866c)), iVar11 == 0)) &&
               (iVar11 = jsonObjectGetString(0,DAT_002386d4 + 0x238680), iVar11 != 0)) {
              safe_strncpy(param_1,iVar11,param_2);
              uVar9 = 1;
              goto LAB_00238594;
            }
          }
        }
        uVar9 = 0;
LAB_00238594:
        jsonObjectObjectDelete(iVar4);
        return uVar9;
      }
      __src = (void *)(DAT_002386b0 + 0x23851c);
      memcpy(auStack_448,__src,0x1f);
      local_429 = 0;
      logOutput(auStack_448,0x91,0x59,1,DAT_002386b4 + 0x238538);
      iVar11 = dbgPrintfMaskCheck(0x59);
      if (iVar11 == 0) {
        return 0xffffffff;
      }
      uVar1 = dbgPrintfLvlGet();
      if (1 < uVar1) {
        return 0xffffffff;
      }
      uVar9 = 0x91;
      pcVar2 = (char *)(DAT_002386b8 + 0x23857c);
    }
    printf(pcVar2,__src,uVar9);
  }
  return 0xffffffff;
}


//========================================================
// FUNC kill_telnetd_process @ 0042189c size=140
//========================================================

undefined4 kill_telnetd_process(void)

{
  FILE *__stream;
  int iVar1;
  
  __stream = popen((char *)(DAT_0042192c + 0x4218b4),(char *)(DAT_00421928 + 0x4218b0));
  if (__stream == (FILE *)0x0) {
    iVar1 = dbgPrintfMaskCheck(0x72);
    if (iVar1 != 0) {
      dbgPrintfLvlGet();
    }
    printf((char *)(DAT_00421934 + 0x4218e8),DAT_00421930 + 0x4218e4,0x14);
    return 0xffffffff;
  }
  pclose(__stream);
  iVar1 = dbgPrintfMaskCheck(0x72);
  if (iVar1 != 0) {
    dbgPrintfLvlGet();
  }
  printf((char *)(DAT_0042193c + 0x421920),DAT_00421938 + 0x42191c,0x1a);
  return 0;
}


//========================================================
// FUNC enable_telnetd_process @ 00421944 size=196
//========================================================

undefined4 enable_telnetd_process(undefined4 param_1)

{
  FILE *__stream;
  int iVar1;
  undefined4 uVar2;
  char local_28 [32];
  
  local_28[0] = '\0';
  local_28[1] = '\0';
  local_28[2] = '\0';
  local_28[3] = '\0';
  memset(local_28 + 4,0,0x1c);
  snprintf(local_28,0x20,(char *)(DAT_00421a08 + 0x42197c),param_1);
  __stream = popen(local_28,(char *)(DAT_00421a0c + 0x421990));
  if (__stream == (FILE *)0x0) {
    iVar1 = dbgPrintfMaskCheck(0x72);
    if (iVar1 != 0) {
      dbgPrintfLvlGet();
    }
    printf((char *)(DAT_00421a14 + 0x4219c4),DAT_00421a10 + 0x4219c0,0x28);
    uVar2 = 0xffffffff;
  }
  else {
    pclose(__stream);
    iVar1 = dbgPrintfMaskCheck(0x72);
    if (iVar1 != 0) {
      dbgPrintfLvlGet();
    }
    printf((char *)(DAT_00421a1c + 0x421a00),DAT_00421a18 + 0x4219fc,0x2e);
    uVar2 = 0;
  }
  return uVar2;
}


//========================================================
// FUNC telnetd_config_set_callbk @ 00421be4 size=100
//========================================================

undefined4 telnetd_config_set_callbk(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 == 0) {
    uVar1 = kill_telnetd_process();
    return uVar1;
  }
  if (**(int **)(DAT_00421c48 + 0x421bf4 + DAT_00421c4c) == param_2) {
    if (**(int **)(DAT_00421c48 + 0x421bf4 + DAT_00421c50) == param_1) {
      return 0;
    }
  }
  iVar2 = kill_telnetd_process();
  if (iVar2 == -1) {
    return 0xffffffff;
  }
  uVar1 = enable_telnetd_process(param_2);
  return uVar1;
}


//========================================================
// FUNC MmtAteParse @ 004ada20 size=244
//========================================================

undefined4 MmtAteParse(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  char *__delim;
  undefined4 in_stack_000003f8;
  char *local_134;
  undefined4 auStack_130 [65];
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  memset(auStack_130,0,0x100);
  local_134 = (char *)0x0;
  pcVar1 = strtok_r((char *)((int)&uStack_c + 2),(char *)(DAT_004adb14 + 0x4ada64),&local_134);
  __delim = (char *)(DAT_004adb18 + 0x4ada7c);
  puVar5 = auStack_130;
  for (uVar3 = 0; (int)uVar3 < 0x40 && pcVar1 != (char *)0x0; uVar3 = uVar3 + 1) {
    *puVar5 = pcVar1;
    pcVar1 = strtok_r((char *)0x0,__delim,&local_134);
    puVar5 = puVar5 + 1;
  }
  if (uVar3 == 0x40 && pcVar1 != (char *)0x0) {
    uVar3 = 0xffffffff;
  }
  if (uVar3 - 1 < 0x40) {
    uVar4 = 0;
    uVar2 = 0;
    do {
      if (uVar3 - 1 == uVar4) {
        uVar2 = 1;
      }
      puVar5 = auStack_130 + uVar4;
      uVar4 = uVar4 + 1;
      FUN_004ad2fc(*puVar5,param_1,in_stack_000003f8,uVar2);
    } while (uVar4 != uVar3);
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


//========================================================
// FUNC iptablesGetRuleNumByComment @ 0054df38 size=404
//========================================================

int iptablesGetRuleNumByComment(int param_1,char *param_2,char *param_3,char *param_4)

{
  FILE *__stream;
  int iVar1;
  int iVar2;
  uint uVar3;
  bool bVar4;
  char acStack_838 [31];
  undefined1 local_819;
  char local_818 [1023];
  undefined1 local_419;
  char local_418 [1024];
  
  local_818[0] = '\0';
  local_818[1] = '\0';
  local_818[2] = '\0';
  local_818[3] = '\0';
  memset(local_818 + 4,0,0x3fc);
  local_418[0] = '\0';
  local_418[1] = '\0';
  local_418[2] = '\0';
  local_418[3] = '\0';
  memset(local_418 + 4,0,0x3fc);
  if ((((param_2 != (char *)0x0 && param_1 != 0) &&
       (bVar4 = param_4 == (char *)0x0 || param_3 == (char *)0x0,
       param_4 != (char *)0x0 && param_3 != (char *)0x0)) && (*param_2 != '\0')) &&
     ((*param_3 != '\0' && (*param_4 != '\0')))) {
    snprintf(local_418,0x400,(char *)(DAT_0054e0cc + 0x54dff4),param_1,param_2,param_3,param_4);
    __stream = popen(local_418,(char *)(DAT_0054e0d0 + 0x54e008));
    if (__stream != (FILE *)0x0) {
      fread(local_818,1,0x400,__stream);
      local_419 = bVar4;
      pclose(__stream);
      if ((local_818[0] != '\0') && (iVar1 = atoi(local_818), 0 < iVar1)) {
        strncpy(acStack_838,(char *)(DAT_0054e0d4 + 0x54e064),0x1f);
        local_819 = bVar4;
        logOutput(acStack_838,DAT_0054e0dc,0x14,1,DAT_0054e0d8 + 0x54e078,iVar1);
        iVar2 = dbgPrintfMaskCheck(0x14);
        if (iVar2 == 0) {
          return iVar1;
        }
        uVar3 = dbgPrintfLvlGet();
        if (1 < uVar3) {
          return iVar1;
        }
        printf((char *)(DAT_0054e0e4 + 0x54e0c8),DAT_0054e0e0 + 0x54e0c4,DAT_0054e0dc,iVar1);
        return iVar1;
      }
    }
  }
  return -1;
}


//========================================================
// FUNC hsan_checkCalibration @ 00586080 size=452
//========================================================

undefined4 hsan_checkCalibration(void)

{
  ushort uVar1;
  size_t __n;
  int iVar2;
  void *__s;
  char *__format;
  uint uVar3;
  FILE *__stream;
  undefined4 uVar4;
  char local_50 [64];
  
  local_50[0] = '\0';
  local_50[1] = '\0';
  local_50[2] = '\0';
  local_50[3] = '\0';
  memset(local_50 + 4,0,0x3c);
  __n = flashGetPartitionSize(2);
  if (__n == 0) {
    iVar2 = dbgPrintfMaskCheck(0x72);
    if (iVar2 != 0) {
      dbgPrintfLvlGet();
    }
    printf((char *)(DAT_00586248 + 0x5860e0),DAT_00586244 + 0x5860dc,0x22,0);
    return 0xfffffffe;
  }
  __s = (void *)mcbAlign(0xf,__n);
  if (__s == (void *)0x0) {
    iVar2 = dbgPrintfMaskCheck(0x72);
    if (iVar2 != 0) {
      dbgPrintfLvlGet();
    }
    printf((char *)(DAT_00586250 + 0x586130),DAT_0058624c + 0x58612c,0x29);
    return 0xfffffffe;
  }
  memset(__s,0,__n);
  iVar2 = flashReadPartition(2,__s,__n);
  if (iVar2 == 0) {
    iVar2 = getCaltagOffset();
    uVar1 = *(ushort *)((int)__s + iVar2);
    uVar3 = getCaltagValueBand(0);
    if (uVar1 != uVar3) {
      uVar4 = 0xffffffff;
      goto LAB_00586188;
    }
    __stream = popen((char *)(DAT_00586260 + 0x5861c4),(char *)(DAT_0058625c + 0x5861c0));
    if (__stream != (FILE *)0x0) {
      memset(local_50,0,0x40);
      fread(local_50,1,0x3f,__stream);
      pclose(__stream);
      iVar2 = strcmp(local_50,(char *)(DAT_0058626c + 0x586238));
      uVar4 = 0;
      if (iVar2 != 0) {
        uVar4 = 0xfffffffe;
      }
      goto LAB_00586188;
    }
    iVar2 = dbgPrintfMaskCheck(0x72);
    if (iVar2 != 0) {
      dbgPrintfLvlGet();
    }
    uVar4 = 0x45;
    iVar2 = DAT_00586264 + 0x5861f4;
    __format = (char *)(DAT_00586268 + 0x5861f8);
  }
  else {
    iVar2 = dbgPrintfMaskCheck(0x72);
    if (iVar2 != 0) {
      dbgPrintfLvlGet();
    }
    uVar4 = 0x31;
    iVar2 = DAT_00586254 + 0x586180;
    __format = (char *)(DAT_00586258 + 0x586184);
  }
  printf(__format,iVar2,uVar4);
  uVar4 = 0xfffffffe;
LAB_00586188:
  mcbFree(__s);
  return uVar4;
}


