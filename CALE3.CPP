#include <iostream.h>
#include <dos.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#define MAXYEAR 999999999
  long double GMD=85.0;

  unsigned char mes;
  unsigned long an,anbk;
  char meses[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  unsigned long Festivos[12][31][2];
  int Dia[12][31];
  int DiaR[12][31];

void pide(int PDmes=0, unsigned long PDanio=0) {
  if(PDmes) {
    mes=PDmes;
    an=PDanio;
  }
  else {
    pedira:
    textattr((LIGHTGRAY<<4)+BLACK);
    clrscr();
    textattr((LIGHTGRAY<<4)+BLACK);
    cprintf("\n\n\n   Deme el mes deseado: ");
    scanf("%d",&mes);
    if(mes>12||mes<1) goto pedira;
    cprintf("\n   Deme el a¤o deseado: ");
    scanf("%D",&an);
    if(an>MAXYEAR) goto pedira;
  }
  textattr((LIGHTGRAY<<4)+BLACK);
  clrscr();
  printf("\n");
  printf("\n");
  textattr((LIGHTGRAY<<4)+BLUE);
  cprintf("            CALENDARIO JULIANO-GREGORIANO PERPETUO\n\r");
  textattr((LIGHTGRAY<<4)+BLACK);
  cprintf("            ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿\n\r");
  cprintf("            ³                                                       ³\n\r");
  cprintf("            ÃÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄ´\n\r");
  cprintf("            ³       ³       ³       ³       ³       ³       ³       ³\n\r");
  cprintf("            ÃÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄ´\n\r");
  cprintf("            ³       ³       ³       ³       ³       ³       ³       ³\n\r");
  cprintf("            ÃÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄ´\n\r");
  cprintf("            ³       ³       ³       ³       ³       ³       ³       ³\n\r");
  cprintf("            ÃÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄ´\n\r");
  cprintf("            ³       ³       ³       ³       ³       ³       ³       ³\n\r");
  cprintf("            ÃÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄ´\n\r");
  cprintf("            ³       ³       ³       ³       ³       ³       ³       ³\n\r");
  cprintf("            ÃÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄ´\n\r");
  cprintf("            ³       ³       ³       ³       ³       ³       ³       ³\n\r");
  cprintf("            ÃÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄ´\n\r");
  cprintf("            ³       ³       ³       ³       ³       ³       ³       ³\n\r");
  cprintf("            ÀÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÁÄ[   ]ÄÙ\n\r");
  textattr((LIGHTGRAY<<4)+BLUE);
  cprintf("           Para cambiar de mes o de a¤o                   %c  <ÄÄ¿   \n\r",30);
  cprintf("           utilice las flechas del teclado:     meses-> %c þ %c   ÃÄa¤os  \n\r",17,16);
  cprintf("           F3 = elegir el mes y el a¤o.                   %c  <ÄÄÙ    \n\r",31);

  textattr((LIGHTGRAY<<4)+BLUE);
  gotoxy(16,7); cprintf("Dom");
  gotoxy(24,7); cprintf("Lun");
  gotoxy(32,7); cprintf("Mar");
  gotoxy(40,7); cprintf("Mie");
  gotoxy(48,7); cprintf("Jue");
  gotoxy(56,7); cprintf("Vie");
  gotoxy(64,7); cprintf("Sab");

}
inline int biciesto(unsigned long anio)
{
  int d;
  if(anio-((anio/4)*4)) d=0;
  else {
    d=1;
    unsigned int siglo=anio/100;
    unsigned long year=(unsigned long)(anio-((siglo<<6)+(siglo<<5)+(siglo<<2)));
    if(year==0) if( (anio-((anio/400)*400)) && anio>1582 ) d=0;
  }
  return d;
}
inline int es_menor(long double  el, long double ol)
{
  long double eh,oh;
  if(el>=180.0) el=360.0-el;
  if(ol>=180.0) ol=360.0-ol;
  eh=360.0-el;
  oh=360.0-ol;
  if(el<ol&&eh>oh) return 1;
  return 0;
}
void GetMoon(unsigned long anbk)
{
  long double totdays=1721047.0;
  long double ip, iq;
  long double old=180.0;
  int duper=0, mds, dds;

  if(anbk>1582) {
    unsigned long bics=(unsigned long)(anbk/4)-(unsigned long)(anbk/100)+(unsigned long)(anbk/400)+12;
    totdays+=( (anbk*365)+bics );
  }
  else {
    unsigned long bics=(unsigned long)(anbk/4);
    totdays+=( (anbk*365)+bics );
  }
  int d=biciesto(anbk), dd;
  int t=0;
  for(int mes=1; mes<=12;mes++) {
    if(mes==2&&d) dd=1;
    else dd=0;
    for(int dia=1;dia<=meses[(unsigned int)mes-1]+dd;dia++, t++) {
      ip=(totdays+t)/29.53058868;
      iq=(ip-floorl(ip))*360.0;
      iq+=GMD;
      while(iq>=360.0) iq-=360.0;
      Dia[mes-1][dia-1]=LIGHTGRAY;
      if(es_menor(iq,15)||duper) {
        if(es_menor(iq,old)) {
          mds=mes;
          dds=dia;
          duper=1;
        }
        else if(duper) {
          Dia[mds-1][dds-1]=BLUE;
          duper=0;
        } /**/
      }
      old=iq;
    }
  }
}
void main()
{
  unsigned int ddia[7];
  char m=0,n,iq=1;
  char *mesesa[12] = {"Enero","Febrero","Marzo","Abril","Mayo","Junio","Julio","Agosto","Septiembre","Octubre","Noviembre","Diciembre"};
  unsigned long anio;//

  unsigned long siglo;
  unsigned int tabla[39][2], Mooniza;
  char NB[10];
  unsigned long Fanio;
  int Fdia, Fmes;
  char FR[205];
  char *Fbuffer;
  char *Nbuffer;
  int mmes, qdia, ttmp;
  unsigned long tmp, tmpd, tmpe, tmpf=4, d, dd,qq,q;//

  for(mmes=0;mmes<12;mmes++)
    for(qdia=0;qdia<31;qdia++)
      Festivos[mmes][qdia][0]=0;
  FILE *arch=fopen("FESTIVOS.DAT","rt");
  if(arch) {
    int linea=0;
    while( fgets(FR,200,arch) ) {
      int largo=strlen(FR);
      Fbuffer=FR+largo;
      for(ttmp=0;ttmp<largo;ttmp++, Fbuffer--)
        if(*Fbuffer<' ') *Fbuffer='\0';
        else break;
      Fbuffer=FR;
      linea++;
      while(*Fbuffer==' ') Fbuffer++;
      if(*Fbuffer==';') continue;
      int error=0;
//-DIA:----------------------------------
      Nbuffer=NB;
      for(ttmp=0;ttmp<2;ttmp++, *Fbuffer++) {
        if(*Fbuffer>='0'&&*Fbuffer<='9')
          *Nbuffer++=*Fbuffer;
        else if(*Fbuffer=='/'||*Fbuffer==' ') {
          *Nbuffer++='\0';
          break;
        }
        else error=1;
      }
      if(error) goto bad;
      Fdia=atoi(NB);
//-MES:----------------------------------
      Fbuffer++;
      Nbuffer=NB;
      for(ttmp=0;ttmp<2;ttmp++, *Fbuffer++) {
        if(*Fbuffer>='0'&&*Fbuffer<='9')
          *Nbuffer++=*Fbuffer;
        else if(*Fbuffer=='/'||*Fbuffer==' ') {
          *Nbuffer++='\0';
          break;
        }
        else error=2;
      }
      if(error) goto bad;
      Fmes=atoi(NB);
//-A¥O:----------------------------------
      Fbuffer++;
      Nbuffer=NB;
      for(ttmp=0;ttmp<10;ttmp++, *Fbuffer++) {
        if(*Fbuffer>='0'&&*Fbuffer<='9')
          *Nbuffer++=*Fbuffer;
        else if(*Fbuffer==' '||*Fbuffer=='\0') {
          *Nbuffer++='\0';
          break;
        }
        else error=3;
      }
      if(error) goto bad;
      Fanio=strtoul(NB, &Nbuffer, 10);
      if(Fanio>MAXYEAR) error=4;
      if(Fmes>12) error=5;
      if(biciesto(Fanio)&&Fmes==2) dd=1;
      else dd=0;
      if(Fdia>meses[(unsigned int)Fmes-1]+dd) error=6;
      if(!error) {
        Festivos[Fmes-1][Fdia-1][0]=1;
        Festivos[Fmes-1][Fdia-1][1]=Fanio;
      }
//---------------------------------------
      bad:
      if(error) {
        cout<<endl<<endl<<"El archivo FESTIVOS.DAT contiene un error ("<<error<<") en la linea: "<<linea;
        cout<<endl<<"Presione cualquier tecla para ignorar el error.";
        getch();
      }
    }
    fclose(arch);
  }
  for(q=0;q<19;q++) {
    tabla[37-(q<<1)-1][0]=(q+1)*100+50;
    tabla[37-(q<<1)][0]=(q+1)*100;
  }
  tabla[0][1]=0;
  tabla[1][1]=1;
  tabla[2][1]=2;
  tabla[3][1]=3;
  tabla[4][1]=4;
  tabla[5][1]=5;
  tabla[6][1]=6;
  tabla[7][1]=6;
  for(qq=3,q=8;q<38;q+=2) {
    tabla[q][1]=qq;
    tabla[q+1][1]=qq++;
    if(qq>6) qq=0;
  }
  tabla[38][0]=50;
  tabla[38][1]=4;

struct date PDd;
getdate(&PDd);
pide(PDd.da_mon, PDd.da_year);
while(m!=27) {
  tmpf=4;
  anbk=an;
  gotoxy(15,5); printf("                                                    ");
 if(iq==1) {
	gotoxy(64,20);
	printf("   ");
  textbackground(LIGHTGRAY);
  for(tmp=1;tmp<=7;tmp++) {
    gotoxy(8+8*(unsigned int)tmp,9); cprintf("  ");
    gotoxy(8+8*(unsigned int)tmp,11); cprintf("  ");
    gotoxy(8+8*(unsigned int)tmp,13); cprintf("  ");
    gotoxy(8+8*(unsigned int)tmp,15); cprintf("  ");
    gotoxy(8+8*(unsigned int)tmp,17); cprintf("  ");
    gotoxy(8+8*(unsigned int)tmp,19); cprintf("  ");
  }
  iq=0;
 }
  textattr((LIGHTGRAY<<4)+RED);
  gotoxy(40-(strlen(mesesa[mes-1])>>1),5); cprintf("%s",mesesa[mes-1]);
  qq=0;
  if(an>99l) qq=1;
  if(an>9999l) qq=2;
  if(an>999999l) qq=3;
  if(an>99999999l) qq=4;
  if(an>9999999999l) qq=5;
  gotoxy(20-qq,5); cprintf("%lu",an);
  gotoxy(62-qq,5); cprintf("%lu",an);


  siglo=an/100;
  anio=(unsigned int)(an-((siglo<<6)+(siglo<<5)+(siglo<<2)));  //an-siglo*100
  if(siglo>15) {
    if(((siglo-13)&3) == 0) siglo=17;
    else if(((siglo-13)&3) == 1) siglo=18;
         else if(((siglo-13)&3) == 2) siglo=19;
              else if(((siglo-13)&3) == 3) siglo=16;
  }
  an=((siglo<<6)+(siglo<<5)+(siglo<<2))+anio;  //an=siglo*100+anio
  for(tmp=0;tmp<7;tmp++)
    ddia[(unsigned int)tmp]=0;


  int buscapascua=0, pascua=0, pascuaM, YPascua, YPascuaM, Superdia;
  tmp=0;
  for(q=0;q<39;q++) {
    if(an>=tabla[q][0]) {
      tmp=tabla[q][0];
      tmpf=tabla[q][1];
      break;
    }
  }
  for(;tmp<=an;tmp++) {
    if(tmp==an) GetMoon(anbk);
//    if(tmp-((tmp/4)*4)) d=0;
    if(tmp&3) d=0;
    else {
      d=1;
      siglo=tmp/100;
      anio=(unsigned int)(tmp-((siglo<<6)+(siglo<<5)+(siglo<<2)));
//      if(anio==0) if((tmp-((tmp/400)*400))&&tmp>1582) d=0;
      if(anio==0) if((siglo&3)&&tmp>1582) d=0;
    }
    pascua=0;
    if(kbhit()) goto skip;
    for(tmpd=1;tmpd<=12;tmpd++) {
      if(tmpd==2&&d==1) dd=1;
      else dd=0;
      if(tmp==an&&tmpd==mes) {
        if(d==1) {
     	  gotoxy(64,20);
          textattr((LIGHTGRAY<<4)+BLUE);
      	  cprintf("BIS");
          iq=1;
        }
      }
//      if(kbhit()) goto skip;
      for(tmpe=1;tmpe<=meses[(unsigned int)tmpd-1]+dd;tmpe++) {
        if(tmp==1582&&tmpd==10&&tmpe==5) tmpe+=10;
        if(tmpf>6) tmpf=1;
        else tmpf++;
        if(tmpe==1&&tmp==an&&tmpd==mes) Superdia=tmpf;
        if( pascua==0 ) {
          if(Dia[2][tmpe-1]==BLUE) {
            if(tmpd==3&&tmpe>=21+d) buscapascua=1;
            else if(tmpd==4&&tmpe<=26) buscapascua=1;
            else buscapascua=0;
          }
        }
        if(tmpf==1&&buscapascua==1) {
          buscapascua=0;
          pascua=tmpe;
          pascuaM=tmpd;
          YPascua=pascua;
          YPascuaM=pascuaM;
        }
        if(tmp==an&&tmpd==mes) {
          iq=1;
          if(tmpf==1) textattr((LIGHTGRAY<<4)+RED);
          else textattr((LIGHTGRAY<<4)+BLACK);
          if(pascua==tmpe&&pascuaM==tmpd) textattr((LIGHTGRAY<<4)+MAGENTA);
          if(Dia[tmpd-1][tmpe-1]==BLUE) textattr((Dia[tmpd-1][tmpe-1]<<4)+WHITE);
          gotoxy(8+8*tmpf,9+2*(ddia[(unsigned int)tmpf-1])); cprintf("%2d",tmpe);
	  ddia[(unsigned int)tmpf-1]++;
  	  if(tmpe==1)
	    for(qq=0;qq<tmpf-1;qq++) ddia[(unsigned int)qq]++;
        }
      } // Dias, END: for(tmpe=1;tmpe<=meses[(unsigned int)tmpd-1]+dd;tmpe++)
    } // Meses, END: for(tmpd=1;tmpd<=12;tmpd++)
  } // A¤os, END: for(tmp=0;tmp<=an;tmp++)
  for(mmes=0;mmes<12;mmes++)
    for(qdia=0;qdia<31;qdia++)
      if(anbk>=Festivos[mmes][qdia][1])
        DiaR[mmes][qdia]=(int)Festivos[mmes][qdia][0];
      else DiaR[mmes][qdia]=0;
  if(YPascua) {
    YPascua--;
    if(YPascua<1) {
      YPascuaM--;
      YPascua=31;
    }
    DiaR[YPascuaM-1][YPascua-1]=1;
    YPascua--;
    if(YPascua<1) {
      YPascuaM--;
      YPascua=31;
    }
    DiaR[YPascuaM-1][YPascua-1]=1;
    YPascua--;
    if(YPascua<1) {
      YPascuaM--;
      YPascua=31;
    }
    DiaR[YPascuaM-1][YPascua-1]=1;
    YPascua=0;
  }
  if(mes==2&&d) dd=1;
  else dd=0;

  for(tmp=0;tmp<7;tmp++)
    ddia[(unsigned int)tmp]=0;
  for(tmp=0;tmp<Superdia-1;tmp++)
    ddia[(unsigned int)tmp]=1;

  textattr((LIGHTGRAY<<4)+RED);
  for(qdia=1;qdia<=meses[(unsigned int)mes-1]+dd;qdia++) {
    if(anbk==1582&&mes==10&&qdia==5) qdia+=10;
    if(DiaR[mes-1][qdia-1]) {
      if(Dia[tmpd-1][tmpe-1]==BLUE) textattr((Dia[tmpd-1][tmpe-1]<<4)+WHITE);
      else textbackground( Dia[mes-1][qdia-1] );
      gotoxy(8+8*Superdia,9+2*(ddia[(unsigned int)Superdia-1]));
      cprintf("%2d",qdia);
    }
    ddia[(unsigned int)Superdia-1]++;
    if(tmpe==1)
      for(qq=0;qq<Superdia-1;qq++) ddia[(unsigned int)qq]++;
    if(Superdia>6) Superdia=1;
    else Superdia++;
  }

gotoxy(51,3);
otra:
  while(!kbhit());
skip:
  m=getch();
  if(m==0) n=getch();
  if(m!=27) {
    if(m=='q') {
      GMD++;
      if(GMD>=360) GMD=0;
      m=0, n=0;
    }
    else if(m=='a') {
      GMD--;
      if(GMD<0) GMD=359;
      m=0, n=0;
    }
    if(m==0) {
       an=anbk;
       switch(n) {
         case 72: if(an==0) an=MAXYEAR;
                  else an--;
                  break;
         case 80: if(an==MAXYEAR) an=0;
                  else an++;
                  break;
         case 77: if(mes>11) {
                    mes=1;
                    if(an==MAXYEAR) an=0;
                    else an++;
                  }
                  else mes++;
                  break;
         case 75: if(mes<2) {
                    mes=12;
                    if(an==0) an=MAXYEAR;
                    else an--;
                  }
                  else mes--;
                  break;
         case 61: pide();
                  break;
         case 71: mes=1;
                  an=0;
                  break;
         case 79: mes=12;
                  an=MAXYEAR;
                  break;
//         default: printf("\n%d",GMD);
       }
    }
    else goto otra;
  }
}
  gotoxy(1,21);
  textattr(LIGHTGRAY);
  cprintf("                                                                             \n\r");
  cprintf("                                                                             \n\r");
  cprintf("                                                                             \n\r");
  gotoxy(1,21);
}