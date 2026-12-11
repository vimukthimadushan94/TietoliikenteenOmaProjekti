#include <zephyr/kernel.h>
#include <math.h>
#include "confusion.h"
#include "adc.h"
#include "keskipisteet.h"
#include "random_forest_model.h"

/* 
  K-means algorithm should provide 6 center points with
  3 values x,y,z. Let's test measurement system with known
  center points. I.e. x,y,z are supposed to have only values
  1 = down and 2 = up
  
  CP matrix is thus the 6 center points got from K-means algoritm
  teaching process. This should actually come from include file like
  #include "KmeansCenterPoints.h"
  
  And measurements matrix is just fake matrix for testing purpose
  actual measurements are taken from ADC when accelerator is connected.
*/ 

int CP[6][3]={
	                     {1,0,0},
						 {2,0,0},
						 {0,1,0},
						 {0,2,0},
						 {0,0,1},
						 {0,0,2}
};

int measurements[6][3]={
	                     {1,0,0},
						 {2,0,0},
						 {0,1,0},
						 {0,2,0},
						 {0,0,1},
						 {0,0,2}
};

int CM[6][6]= {0};



void printConfusionMatrix(void)
{
	printk("Confusion matrix = \n");
	printk("   cp1 cp2 cp3 cp4 cp5 cp6\n");
	for(int i = 0;i<6;i++)
	{
		printk("cp%d %d   %d   %d   %d   %d   %d\n",i+1,CM[i][0],CM[i][1],CM[i][2],CM[i][3],CM[i][4],CM[i][5]);
	}
}

void makeHundredFakeClassifications(void)
{
   /*******************************************
   Jos ja toivottavasti kun teet toteutuksen paloissa eli varmistat ensin,
   että etäisyyden laskenta 6 keskipisteeseen toimii ja osaat valita 6 etäisyydestä
   voittajaksi sen lyhyimmän etäisyyden, niin silloin voit käyttää tätä aliohjelmaa
   varmistaaksesi, että etäisuuden laskenta ja luokittelu toimii varmasti tunnetulla
   itse keksimälläsi sensoridatalla ja itse keksimilläsi keskipisteillä.
   *******************************************/
   printk("Make your own implementation for this function if you need this\n");
}

void makeOneClassificationAndUpdateConfusionMatrix(int direction)
{
   /**************************************
   Tee toteutus tälle ja voit tietysti muuttaa tämän aliohjelman sellaiseksi,
   että se tekee esim 100 kpl mittauksia tai sitten niin, että tätä funktiota
   kutsutaan 100 kertaa yhden mittauksen ja sen luokittelun tekemiseksi.
   **************************************/
  	struct Measurement m = readADCValue();
	//printk("x = %d,  y = %d,  z = %d",m.x,m.y,m.z);
   int a = calculateDistanceToAllCentrePointsAndSelectWinner(m.x,m.y,m.z);
   CM[direction][a]++;
   //printk("a = %d\n",a);
   //printk("Make your own implementation for this function if you need this\n");

}

int calculateDistanceToAllCentrePointsAndSelectWinner(int x,int y,int z)
{
   /***************************************
   Tämän aliohjelma ottaa yhden kiihtyvyysanturin mittauksen x,y,z,
   laskee etäisyyden kaikkiin 6 K-means keskipisteisiin ja valitsee
   sen keskipisteen, jonka etäisyys mittaustulokseen on lyhyin.
   ***************************************/
   int etaisyys[1][6]={
	               {0,0,0,0,0,0}
   };
   int min = 1000000;
   for (int i = 0; i < 6; i++)
   {
      int kx = keskipisteet[i][0];
      int ky = keskipisteet[i][1];
      int kz = keskipisteet[i][2];
      int etaisyysX = kx - x;
      int etaisyysY = ky - y;
      int etaisyysZ = kz - z;
      etaisyys[0][i] = sqrt(etaisyysX*etaisyysX + etaisyysY*etaisyysY + etaisyysZ*etaisyysZ);
      //printk("etaisyys[%d] = %d\n",i,etaisyys[0][i]);
      if (etaisyys[0][i] < min)
            min = etaisyys[0][i];
   }
   int out = 0;
   for (int i = 0; i < 6; i++)
   {
      if (etaisyys[0][i] == min)
      {
         out = i;
         break;
      }
   }
   //printk("Min = %d\n",min);
   return out;
}

void resetConfusionMatrix(void)
{
	for(int i=0;i<6;i++)
	{ 
		for(int j = 0;j<6;j++)
		{
			CM[i][j]=0;
		}
	}
}

void random_forest(int direction)
{
   struct Measurement m = readADCValue();
   m.x = (double)m.x;
   m.y = (double)m.y;
   m.z = (double)m.z;
   double xyz[3] = {m.x,m.y,m.z};
   int tulos = rf_predict(xyz);
   CM[direction][tulos]++;
}