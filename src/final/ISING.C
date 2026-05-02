
/* Programm Ising2D (1Bit Spin-Codierung)          */

/* fuer GCC mit 800x600 SVGA Graphic               */
/* ca 14.4 Mio Gitterpunkte/s mit 486DX4 133Mhz    */
/* written by Pettrik Steig 07.02.1998             */

/* Aufrufsyntax:                                   */
/* go32 ising K Tstart NB NG Name IBMs Tstep Pspin */
/* hintere Parameter koennen weggelassen werden    */
/* K     : Kantenlaenge des Gitters (int 512)      */
/* Tstart: Anfangstemperatur (double 5.0)          */
/* NB    : Anzahl Bilder (int 10)                  */
/* NS    : Anzahl Schritte je Bild (int 1)         */
/* Name  : Dateiname (char "DATEN.TXT")            */
/* IBMs  : Zusaetzliche IBMinit-Schritte (int 0)   */
/* Tstep : T-Aenderung je Schritt (double 0.0)     */
/* Pspin : p(UP) fuer Init (double 1.0)            */

/* Info:                                           */
/* 0x00000001 UP-Spin (rot)                        */
/* 0x00000000 DOWN-Spin (Gruen)                    */
/* 0x80000000 Spin Nr 1                            */
/* 0x00000001 Spin Nr 32                           */

#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <grx.h>
#include <grxfont.h>

/* Parametervoreinstellung */
#define vK 512            /* Kantenlaenge des 2D-Gitters
                             (muss durch 32 teilbar sein!!!) */
#define vTstart 5.0       /* Anfangstemperatur */
#define vNB 10            /* Anzahl Bilder */
#define vNS 1             /* Anzahl Gitterdurchlaeufe je Bild */
#define vName "DATEN.TXT" /* Dateiname */
#define vIBMs 0           /* Anzahl zusaetzlicher IBM-Schritte */
#define vTstep 0.0        /* Temperaturaenderung je Gitterdurchlauf */
#define vPspin 1.0        /* Wahrscheinlichkeit fuer UP-Spin (rot) */

/* Sonstige Simulationsparameter */
#define Kmax 10240        /* Maximale Gittergroesse */
#define KB 1.0            /* Boltzmannkonstante */
#define J (1.0*KB)        /* Energie eines Spin-Paars */
#define IBM0 1            /* Startwert des Zufallgenerators */
#define IBMx 65539        /* Multiplikator */     

/* Globale Variablen fuer Parameter und Hilfswerte */
int    K;
double Tstart;
int    NB;
int    NS;
char   Name[250];
int    IBMs;
double Tstep;
double Pspin;
int    L;
int    LL;
int    L1;
int    Lg;
int    Lm;

/* Globale Variablen */
unsigned int spin[(Kmax+2)*(Kmax/32+2)+5]; /* Spin-Feld 32Bit INT */
unsigned int ibm;               /* IBM-Zufallsgenerator */
unsigned int kpsf[256];         /* Kirk-Patrick-Stoll Feld */
unsigned int kpsp;              /* Position in kps-Feld */
double T;                       /* Temperatur */
unsigned int w0,w1,w3,w4;       /* Wahrscheinlichkeiten */
int white, black, red, green;   /* Farben fuer GRX-Grafik */
FILE *out;                      /* Ausgabedatei */

void initgrx(void)
{
  GrSetMode(GR_width_height_graphics,800,600);
  if (GrCurrentMode() != GR_width_height_graphics)
    exit(1);
  white=GrAllocColor(255,255,255);
  black=GrAllocColor(0,0,0);
  red=GrAllocColor(255,0,0);
  green=GrAllocColor(0,255,0);

};

void exitgrx(void)
{
  GrSetMode(GR_80_25_text);
};

#define nextkps kpsf[kpsp]=kpsf[(kpsp-103)&255]^kpsf[(kpsp-250)&255];kpsp=(++kpsp)&255;
#define kps (kpsf[kpsp])

void initrnd(void)
{
  int i,j,r;

  ibm=IBM0;
  for (i=0; i<IBMs; i++)
    ibm*=IBMx;
  for (i=0; i<256; i++)
  {
    r=0;
    for (j=0; j<32; j++)
    {
      r+=r;
      ibm*=IBMx;
      if (ibm>2147483647)
        r++;
    };
    kpsf[i]=r;
  };
  kpsp=250;
  for (i=0; i<512; i++)
  {
    nextkps;
  };
};

#define left(i)  ((i>>31)|(i<<1))
#define right(i) ((i<<31)|(i>>1))

void initspin(void)
{
  int i,j,s;

  for (i=Lg; i<(Lg+LL); i++)
  {
    s=0;
    for (j=0; j<32; j++)
    {
      s+=s;
      if ( kps < Pspin*4294967295.0 ) 
        s++;
      nextkps;
    };
    spin[i]=s;
/*    spin[i]=0x0000ffff; */
  };
};

void initw(void)
{
  double b,p0,p1,p3,p4;

  b=-2*J/KB/T;
  p0=1/(1+exp(-4*b));
  p1=1/(1+exp(-2*b));
  p3=1/(1+exp(2*b));
  p4=1/(1+exp(4*b));
  w0=8589934591.0*p0;
  w1=8589934591.0*p1;
  w3=4294967295.0*(2-2*p3);
  w4=4294967295.0*(2-2*p4);
};

void initfile(void)
{
  out=fopen(Name,"w+t");
};

void exitfile(void)
{
  fclose(out);
};

void plotspin(void)
{
  int i,j,x,y,s,px,xm,ym;

  i=Lg+1;
  ym=K;
  if (ym>576)
    ym=576;
  xm=(L-2);
  if (xm>576)
    xm=576;
  for (y=0; y<ym; y++)
  {
    i=Lg+1+y*(xm+2);
    for (x=0; x<xm; x++)
    {
      s=spin[i];
      for (j=0; j<32; j++)
      {
        px=x+j*(L-2);
        if (px<600) {
          if (s>=0) {
            GrPlot(px,y,green);
          } else {
            GrPlot(px,y,red);
          };
        };
        s+=s;
      };
      i++;
    };
  };
};

int sum(unsigned int i)
{
  int s;

  s=0;
  while (i!=0)
  {
    s+=(i&1);
    i>>=1;
  };
  return(s);
};

double mag(void)
{
  int i,x,y;
  unsigned int s,m;
  double f;

  m=0;
  i=Lg+1;
  for (y=0; y<K; y++)
  {
    for (x=0; x<(L-2); x++)
    {
      m+=sum(spin[i]);
      i++;
    };
    i+=2;
  };
  f=m*2;
  return(f/(K*K)-1.0);
};

void SpinStep(void)
{
  int i,io,iu,ir,il,x,y;
  int n;
  unsigned int b0,b1,b2,c0,c1,c2,p0,p1,p2,p3,p4;

  /* Randbedingung oben herstellen */
  for (n=L1; n<Lg; n++)
    spin[n]=spin[n+LL];
  i=Lg+1; io=i-L; iu=i+L; ir=i+1; il=i-1;
  for (y=0; y<K; y++)
  {
    if (y==1)
    {
      /* Randbedingung unten herstellen */
      for (n=Lg; n<(Lg+L); n++)
        spin[n+LL]=spin[n];
    };
    /* Anfang der Zeilenberechnung */
      /* Randbedingung links herstellen */
      spin[il]=right(spin[iu-3]);
      /* Berechnung von spin[i] (erstes Wort) */
      nextkps;
      ibm*=IBMx; p0=(0xffffffff*(ibm<w0))&kps;
      ibm*=IBMx; p1=(0xffffffff*(ibm<w1))&kps;
                 p2=kps;
      ibm*=IBMx; p3=(0xffffffff*(ibm>w3))|kps;
      ibm*=IBMx; p4=(0xffffffff*(ibm>w4))|kps;
      b1=spin[il]^spin[ir];
      b2=spin[il]&spin[ir];
      b0=~(b1|b2);
      c1=spin[io]^spin[iu];
      c2=spin[io]&spin[iu];
      c0=~(c1|c2);
      io++; iu++; ir++; il++;
      spin[il]=( ( p0 &  (b0&c0)                      )
                |( p1 & ((b0&c1) | (b1&c0))           )
                |( p2 & ((b0&c2) | (b1&c1) | (b2&c0)) )
                |( p3 & ((b1&c2) | (b2&c1))           )
                |( p4 &  (b2&c2)                      ) );
      /* Randbedingung rechts herstellen */
      spin[iu-3]=left(spin[il]);
      /* restliche Worte berechnen */
      for (x=1; x<(L-2); x++)
      {
        /* Berechnung von spin[i] */
        nextkps;
        ibm*=IBMx; p0=(0xffffffff*(ibm<w0))&kps;
        ibm*=IBMx; p1=(0xffffffff*(ibm<w1))&kps;
                   p2=kps;
        ibm*=IBMx; p3=(0xffffffff*(ibm>w3))|kps;
        ibm*=IBMx; p4=(0xffffffff*(ibm>w4))|kps;
        b1=spin[il]^spin[ir];
        b2=spin[il]&spin[ir];
        b0=~(b1|b2);
        c1=spin[io]^spin[iu];
        c2=spin[io]&spin[iu];
        c0=~(c1|c2);
        io++; iu++; ir++; il++;
        spin[il]=( ( p0 &  (b0&c0)                      )
                  |( p1 & ((b0&c1) | (b1&c0))           )
                  |( p2 & ((b0&c2) | (b1&c1) | (b2&c0)) )
                  |( p3 & ((b1&c2) | (b2&c1))           )
                  |( p4 &  (b2&c2)                      ) );
      };
    /* Ende der Zeilenberechnung */
    io+=2; iu+=2; ir+=2; il+=2;
  };
};

int main(int argc, char *argv[])
{
  int i,j;
  double m;
  char c100[100];
  char *endp;

  K=vK;           if (argc>1) K=strtol(argv[1],&endp,10);
  Tstart=vTstart; if (argc>2) Tstart=strtod(argv[2],&endp);
  NB=vNB;         if (argc>3) NB=strtol(argv[3],&endp,10);
  NS=vNS;         if (argc>4) NS=strtol(argv[4],&endp,10);
  strcpy(Name,vName); if (argc>5) strcpy(Name,argv[5]);
  IBMs=vIBMs;     if (argc>6) IBMs=strtol(argv[6],&endp,10); 
  Tstep=vTstep;   if (argc>7) Tstep=strtod(argv[7],&endp);
  Pspin=vPspin;   if (argc>8) Pspin=strtod(argv[8],&endp);
  K=K/32; K=K*32; if (K>Kmax) K=Kmax;
  L=(K/32+2);     /* INT je Zeile   */
  LL=(L*K);       /* INT je Ebene   */
  L1=1;           /* erste Position der ersten Zeile */
  Lg=(L1+L);      /* erste Position des 2D-Gitters */
  Lm=(Lg+LL+L-1); /* letzte Position im Feld */

  initfile();
  initgrx();
  initrnd();
  initspin();
  sprintf(c100,"Kantenl„nge %d",K);
  GrTextXY(600,20,c100,white,black);
  fprintf(out,"Ising2D-Simulation\n");
  fprintf(out,"Gr”áe : %d x %d\n",K,K);
  fprintf(out,"Kb    : %f\n",KB);
  fprintf(out,"J     : %f\n",J);
  fprintf(out,"Pspin : %f\n",Pspin);
  fprintf(out,"IBMs  : %d\n\n",IBMs);
  fprintf(out,"time m T\n\n");

  T=Tstart;
  for (i=0; i<NB; i++)
  {
    plotspin();
    sprintf(c100,"Bild Nr. %d",i);
    GrTextXY(600,40,c100,white,black);
    sprintf(c100,"Time: %d",(i*NS));
    GrTextXY(600,60,c100,white,black);
    sprintf(c100,"T: %f",T);
    GrTextXY(600,80,c100,white,black);
    m=mag();
    sprintf(c100,"m: %f",m);
    GrTextXY(600,100,c100,white,black);
    fprintf(out,"%d %15.12f %15.8f\n",(i*NS),m,T);

    initw();
    for (j=0; j<NS; j++)
    {
      nextkps;
      T+=Tstep;
      initw();
      SpinStep();
    };
  };
  fprintf(out,"\nready\n");
  exitgrx();
  exitfile();
  return(0);
};
