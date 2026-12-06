#include <string.h>
#include <stdio.h>
#include <conio.h>
  unsigned char mes;
  unsigned long an,anbk;

void pide(void) {
  pedira:
  textattr(LIGHTGRAY);
  clrscr();
  textattr(WHITE);
  cprintf("\n\n\n   Deme el mes deseado: ");
  scanf("%d",&mes);
  if(mes>12||mes<1) goto pedira;
  cprintf("\n   Deme el a¤o deseado: ");
  scanf("%D",&an);

  textattr(LIGHTGRAY);
  clrscr();
  printf("\n");
  printf("\n");
  textattr(WHITE);
  cprintf("            CALENDARIO JULIANO-GREGORIANO PERPETUO\n\r");
  textattr(LIGHTGRAY);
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
  textattr(DARKGRAY);
  cprintf("           Para cambiar de mes o de a¤o                   %c  <ÄÄ¿   \n\r",30);
  cprintf("           utilice las flechas del teclado:     meses-> %c þ %c   ÃÄa¤os  \n\r",17,16);
  cprintf("           F3 = elegir el mes y el a¤o.                   %c  <ÄÄÙ    \n\r",31);

  textattr(YELLOW);
  gotoxy(16,7); cprintf("Dom");
  gotoxy(24,7); cprintf("Lun");
  gotoxy(32,7); cprintf("Mar");
  gotoxy(40,7); cprintf("Mie");
  gotoxy(48,7); cprintf("Jue");
  gotoxy(56,7); cprintf("Vie");
  gotoxy(64,7); cprintf("Sab");

}
void main()
{
  unsigned int ddia[7];
  char m=0,iq=1;
  char *mesesa[12] = {"Enero","Febrero","Marzo","Abril","Mayo","Junio","Julio","Agosto","Septiembre","Octubre","Noviembre","Diciembre"};
  char meses[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  unsigned int anio;

  unsigned int tmp, tmpd, tmpe, tmpf=4, d, dd,qq,q;
  unsigned long siglo;
  unsigned int tabla[39][2];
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
/*  for(q=0;q<39;q++) {
    printf("%d  %d\n",tabla[q][0],tabla[q][1]);
getch();
  } /**/

pide();
while(m!=27) {
  tmpf=4;
  anbk=an;
  gotoxy(15,5); printf("                                                    ");
 if(iq==1) {
	gotoxy(64,20);
	printf("   ");
  for(tmp=1;tmp<=7;tmp++) {
    gotoxy(8+8*(unsigned int)tmp,9); printf("  ");
    gotoxy(8+8*(unsigned int)tmp,11); printf("  ");
    gotoxy(8+8*(unsigned int)tmp,13); printf("  ");
    gotoxy(8+8*(unsigned int)tmp,15); printf("  ");
    gotoxy(8+8*(unsigned int)tmp,17); printf("  ");
    gotoxy(8+8*(unsigned int)tmp,19); printf("  ");
  }
  iq=0;
 }
  textattr(GREEN);
  gotoxy(40-(strlen(mesesa[mes-1])>>1),5); cprintf("%s",mesesa[mes-1]);
  textattr(WHITE);
  qq=0;
  if(an>99l) qq=1;
  if(an>9999l) qq=2;
  if(an>999999l) qq=3;
  if(an>99999999l) qq=4;
  if(an>9999999999l) qq=5;
  gotoxy(20-qq,5); cprintf("%lu",an);
  gotoxy(62-qq,5); cprintf("%lu",an);


  siglo=an/100;
  anio=(unsigned int)(an-((siglo<<6)+(siglo<<5)+(siglo<<2)));
  if(siglo>15) {
    if(((siglo-13)&3) == 0) siglo=17;
    else if(((siglo-13)&3) == 1) siglo=18;
         else if(((siglo-13)&3) == 2) siglo=19;
              else if(((siglo-13)&3) == 3) siglo=16;
  }
  an=((siglo<<6)+(siglo<<5)+(siglo<<2))+anio;
  for(tmp=0;tmp<7;tmp++)
    ddia[(unsigned int)tmp]=0;
  for(tmp=0;tmp<=an;tmp++) {
    if(tmp==0) {
      for(q=0;q<39;q++) {
        if(an>=tabla[q][0]) {
          tmp=tabla[q][0];
          tmpf=tabla[q][1];
          break;
        }
      }
    }
    if(tmp-((tmp/4)*4)) d=0;
    else {
      d=1;
      siglo=tmp/100;
      anio=(unsigned int)(tmp-((siglo<<6)+(siglo<<5)+(siglo<<2)));
      if(anio==0) {
	 if((tmp-((tmp/400)*400))&&tmp>1582) d=0;
      }
    }
    for(tmpd=1;tmpd<=12;tmpd++)
    {
    if(tmpd==2&&d==1) dd=1;
      else dd=0;
    if(tmp==an&&tmpd==mes) {
      if(d==1) {
       	gotoxy(64,20);
        textattr(LIGHTBLUE);
      	cprintf("BIS");
        iq=1;
      }
    }
    if(kbhit()) goto skip;
    for(tmpe=1;tmpe<=meses[(unsigned int)tmpd-1]+dd;tmpe++)
    {
    	 if(tmp==1582&&tmpd==10&&tmpe==5) tmpe+=10;
       if(tmpf>6) tmpf=1;
       else tmpf++;
       if(tmp==an&&tmpd==mes) {
       iq=1;
/*       if(tmpf==1||tmpf==7) textattr(LIGHTRED);*/
       if(tmpf==1) textattr(LIGHTRED);
       else textattr(WHITE);
	     gotoxy(8+8*tmpf,9+2*(ddia[(unsigned int)tmpf-1])); cprintf("%2d",tmpe);
  	   ddia[(unsigned int)tmpf-1]++;
  	   if(tmpe==1)
	     for(qq=0;qq<tmpf-1;qq++) ddia[(unsigned int)qq]++;
	   }
      }
   }
  }
gotoxy(51,3);
otra:
  while(!kbhit());
skip:
  m=getch();
  if(m!=27) {
    if(m==0) {
       m=getch();
       an=anbk;
       switch(m) {
         case 72: an--;
                  break;
         case 80: an++;
                  break;
         case 77: if(mes>11) { mes=1; an++; }
                  else mes++;
                  break;
         case 75: if(mes<2) { mes=12; an--; }
                  else mes--;
                  break;
         case 61: pide();
                  break;
         case 71: mes=1;
                  an=0;
                  break;
         case 79: mes=12;
                  an=(-1);
                  break;
/*         default: printf("%d",m);*/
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