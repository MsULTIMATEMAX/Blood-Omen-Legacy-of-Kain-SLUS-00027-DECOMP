/* Tamanos, posiciones de campos y constantes de PsyQ que usa el proyecto.
 * tools/psyq_layout/comprobar.sh los compila con include/psyq.h y con las
 * cabeceras de un SDK de PsyQ, y compara los resultados. */
#define OFF(T,f) ((int)&((T *)0)->f)
int layout[] = {
 sizeof(RECT), OFF(RECT,w),
 sizeof(DR_ENV),
 sizeof(DRAWENV), OFF(DRAWENV,ofs), OFF(DRAWENV,tw), OFF(DRAWENV,tpage), OFF(DRAWENV,dtd), OFF(DRAWENV,dr_env),
 sizeof(DISPENV), OFF(DISPENV,screen), OFF(DISPENV,isinter),
 sizeof(POLY_FT4), OFF(POLY_FT4,clut), OFF(POLY_FT4,tpage), OFF(POLY_FT4,x3),
 sizeof(TILE), OFF(TILE,w),
 sizeof(DR_MODE), OFF(DR_MODE,code),
 sizeof(struct DIRENTRY), OFF(struct DIRENTRY,size), OFF(struct DIRENTRY,system),
 sizeof(SPRT), OFF(SPRT,u0), OFF(SPRT,clut), OFF(SPRT,w),
 sizeof(POLY_F4), OFF(POLY_F4,x3),
 sizeof(POLY_GT4), OFF(POLY_GT4,x1), OFF(POLY_GT4,tpage), OFF(POLY_GT4,x3), OFF(POLY_GT4,v3),
 sizeof(SpuVoiceAttr), OFF(SpuVoiceAttr,volume), OFF(SpuVoiceAttr,pitch), OFF(SpuVoiceAttr,addr), OFF(SpuVoiceAttr,a_mode), OFF(SpuVoiceAttr,ar), OFF(SpuVoiceAttr,sl), OFF(SpuVoiceAttr,adsr2),
 SPU_VOICE_VOLL|SPU_VOICE_VOLR|SPU_VOICE_PITCH|SPU_VOICE_WDSA|SPU_VOICE_ADSR_AMODE|SPU_VOICE_ADSR_SMODE|SPU_VOICE_ADSR_RMODE|SPU_VOICE_ADSR_AR|SPU_VOICE_ADSR_DR|SPU_VOICE_ADSR_SR|SPU_VOICE_ADSR_RR|SPU_VOICE_ADSR_SL,
 SPU_VOICE_LINEARIncN, SPU_VOICE_LINEARDecN, SPU_OFF, SPU_ON, SPU_RESET, SPU_TRANSFER_WAIT,
 sizeof(SpuCommonAttr), OFF(SpuCommonAttr,mvol), OFF(SpuCommonAttr,cd), OFF(SpuCommonAttr,ext),
 SPU_COMMON_MVOLL, SPU_COMMON_MVOLR, SPU_TRANSFER_BY_DMA,
 sizeof(CdlLOC), sizeof(StHEADER), OFF(StHEADER,frameCount), OFF(StHEADER,width), OFF(StHEADER,dummy1), OFF(StHEADER,loc),
 CdlSeekL, CdlSeekP, CdlModeRT, CdlModeSpeed, CdlModeStream, RCntCNT1, SPU_RESET
};
