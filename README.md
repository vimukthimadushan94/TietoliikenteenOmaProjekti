# Tietoliikenteen_sovellusprojekti

Tämä GitHub repositorio sisältää syksyllä 2026 tehtyyn tietoliikenteen sovellusprojektiin käytetyt koodit ja dokumentaation. Projektissa on suunniteltu Thingylle client, joka mittaa anturidataa ja välittää tietoa langattomasti IoT-reitittimelle. Reitittemenä käytetään Raspberry Pi:ta. Raspberry välittää dataa Oamkin MySQL-palvelimelle.

Tietokantaan tallentuvaan dataan on TCP-sokettirajapinta ja yksinkertainen HTTP API. Kerättyä dataa haetaan HTTP-rajanpinnasta koodatulla ohjelmalla ja käsitellään koneoppimistarkoituksiin.

# Arkkitehtuurikuva

Arkkitehtuurikuva, joka kuvaa projektin toimintaperiaatetta.
![image](Documents/Arkkitehtuurikuva.png)

# Bluetooth yhteys

Projektissa käytetään nRF5340-mikrokontrolleria ja ADXL355-kiihtyvyysanturia mittausdatan hankkimiseen. Laitteelle koodit on tehty vs coden nrf connet lisäosalla. Data lähetetään bluetooth yhteydellä nRF5340:sta Raspery pi:lle.

nrf5340:

![image](Documents/nrf5340.jfif)

ADXL355:

![image](Documents/adxl355.jfif)

#Tietokanta

Raspery pi:sta mittausdata lähetetään ubuntu serverin tietokantaan, josta se voidaan hakea csv tiedostoon.
Tietokannan rakenne:

![image](Documents/tietokanta.png)

#K-means algoritmi

K-means algoritmin avulla mittausdatasta arvotaan 6 keskipistettä. Varmistetaan, että jokainen arvottu piste on lähin ainakin yhteen data pisteeseen. Arvotut pisteet (x) ja niiden lähimmät data pisteet voidaan visualisoida.

![image](Documents/pisteet.png)


# Confusion Matrix

K-mean algoritmin avulla saatujen keskipisteiden avulla voidaan toteuttaa konfuusiomatriisi. Matriisin tarkoituksena on ottaa kiihtyvyysanturilta 100kpl mittauksia ja ennustaa keskipisteiden avulla missä suunnassa anturi on ollut mittauksen aikana.

![image](Documents/confusion_matrix.png)

