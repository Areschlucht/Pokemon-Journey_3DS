#include "locations.h"
static int lang,lighting;
static const char *ui[5][21]={
 {"MAP","AREAS","PIN","RECALL","VOXEL","CENTER","SPEED","OPTION","SELECT AREA","OPTIONS","FPS COUNTER","CAMERA FRAME","LIGHT","LANGUAGE","ENGLISH","DAY","SUNSET","NIGHT","ON","OFF","AREA"},
 {"MAPPA","ZONE","SEGNA","TORNA","VOXEL","CENTRA","TURBO","OPZ.","SCEGLI ZONA","OPZIONI","MOSTRA FPS","RIQUADRO","LUCE","LINGUA","ITALIANO","GIORNO","TRAMONTO","NOTTE","SÌ","NO","ZONA"},
 {"MAPA","ZONAS","MARCAR","VOLVER","VOXEL","CENTRO","TURBO","OPC.","ELIGE ZONA","OPCIONES","MOSTRAR FPS","MARCO","LUZ","IDIOMA","ESPAÑOL","DÍA","OCASO","NOCHE","SÍ","NO","ZONA"},
 {"CARTE","ZONES","REPÈRE","RETOUR","VOXEL","CENTRE","TURBO","OPT.","CHOISIR UNE ZONE","OPTIONS","AFFICHER FPS","CADRE","LUMIÈRE","LANGUE","FRANÇAIS","JOUR","SOIR","NUIT","OUI","NON","ZONE"},
 {"KARTE","GEBIET","MARKE","ZURÜCK","VOXEL","MITTE","TEMPO","OPTION","GEBIET WÄHLEN","OPTIONEN","FPS ANZEIGEN","RAHMEN","LICHT","SPRACHE","DEUTSCH","TAG","ABEND","NACHT","AN","AUS","GEBIET"}
};
static const char *places[4][20]={
 {"SMERALDOPOLI","BIANCAVILLA","","PLUMBEOPOLI","CELESTOPOLI","ARANCIOPOLI","LAVANDONIA","AZZURROPOLI","ZAFFERANOPOLI","FUCSIAPOLI","ISOLA CANNELLA","ALTOPIANO BLU","BORGO AMBRA","PRIMISOLA","SECONDISOLA","TERZISOLA","QUARTISOLA","QUINTISOLA","SESTISOLA","SETTIMISOLA"},
 {"CIUDAD VERDE","PUEBLO PALETA","","CIUDAD PLATEADA","CIUDAD CELESTE","CIUDAD CARMÍN","PUEBLO LAVANDA","CIUDAD AZULONA","CIUDAD AZAFRÁN","CIUDAD FUCSIA","ISLA CANELA","MESETA AÑIL","PUEBLO ÁMBAR","ISLA PRIMA","ISLA SECUNDA","ISLA TERA","ISLA QUARTA","ISLA INTA","ISLA EXTA","ISLA SÉTIMA"},
 {"JADIELLE","BOURG PALETTE","","ARGENTA","AZURIA","CARMIN SUR MER","LAVANVILLE","CÉLADOPOLE","SAFRANIA","PARMANIE","CRAMOIS'ÎLE","PLATEAU INDIGO","BOURG AMBRE","ÎLE 1","ÎLE 2","ÎLE 3","ÎLE 4","ÎLE 5","ÎLE 6","ÎLE 7"},
 {"VERTANIA CITY","ALABASTIA","","MARMORIA CITY","AZURIA CITY","ORANIA CITY","LAVANDIA","PRISMANIA CITY","SAFFRONIA CITY","FUCHSANIA CITY","ZINNOBERINSEL","INDIGO-PLATEAU","BERNSTEINDORF","EILAND EINS","EILAND ZWEI","EILAND DREI","EILAND VIER","EILAND FÜNF","EILAND SECHS","EILAND SIEBEN"}
};
static const char *place(char *msg){
    if(!lang)return locations[indexMap];
    int i=indexMap;
    if(i==48)i=8;
    else if(i==34)i=11;
    else if(i>=40)i-=28;
    else if(i>10||i==2){
        snprintf(msg,40,"%s %02d",ui[lang][20],indexMap+1);
        return msg;
    }
    return places[lang-1][i];
}
#ifdef __3DS__
#define LANGFILE "sdmc:/3ds/JourneyAtlas/language.cfg"
#else
#define LANGFILE "test-language.tmp"
#endif
static int saveFailed;
static void restoreLanguage(void){
    FILE *f=fopen(LANGFILE,"rb");
    lang=0;
    if(f){
        int c=fgetc(f);
        if(c>='0'&&c<='4'&&fgetc(f)==EOF)lang=c-'0';
        fclose(f);
    }
}
static void chooseLanguage(int n){
    lang=n;
    FILE *f=fopen(LANGFILE,"wb");
    saveFailed=!f;
    if(f){
        saveFailed=fputc('0'+n,f)==EOF;
        if(fclose(f))saveFailed=1;
    }
}
