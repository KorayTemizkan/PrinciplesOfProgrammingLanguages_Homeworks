/** 
* 
* @KorayTemizkan Yazar adı ve mail 
* @27.04.025 Programın yazıldığı tarih 
* <p> 
*  Zaman işlemlerinin yazıldığı sınıf
* </p> 
*/ 
package util;

import file.FileReader;
import model.Human;
import model.Planet;
import model.SpaceShip;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.Iterator;
import java.time.temporal.ChronoUnit;


public class Time
{
    public static void advanceOneHour()
    {
    	for (Planet p : FileReader.planets)
    	{
    	    int simdikiSaat = p.getSimdiki_Saat();
    	    int gunKacSaat = p.getGunun_kac_saat_oldugu(); 

    	    if ((simdikiSaat+1) == gunKacSaat)
    	    {
    	        p.setGezegendeki_tarih(p.getGezegendeki_tarih().plusDays(1));  
    	        p.setSimdiki_Saat(0);
    	    }
    	    
    	    else
    	    {
    	        p.setSimdiki_Saat(simdikiSaat + 1); 
    	    }
    	}


        for (SpaceShip s : FileReader.spaceShips)
        {
            if (s.getDurum().equals("Bekliyor"))
            {
                LocalDate gezegenTarihi = getPlanetDate(s.getCikis_gezegeni());
                if (gezegenTarihi.equals(s.getCikis_tarihi()))
                {
                    s.setDurum("Yolda");  
                }
            }
            
            else if (s.getDurum().equals("Yolda"))
            {
                int kalanSaat = s.getKalanSaat();
                if (kalanSaat > 0)
                {
                    s.setKalanSaat(kalanSaat - 1);  
                }
                
 
                if (s.getKalanSaat() == 0)
                {
                    s.setDurum("Vardı");
                }
            }
        }

        
        Iterator<Human> iterator = FileReader.humans.iterator();
        while (iterator.hasNext())
        {
            Human h = iterator.next();
            int omur = h.getKalanOmur();
            omur--;
            if (omur <= 0)
            {
                iterator.remove(); 
            }
            else
            {
                h.setKalanOmur(omur);
            }
        }

        for (Planet p : FileReader.planets)
        {
            int nufus = 0;
            for (Human h : FileReader.humans)
            {
                String aracAdi = h.getUzayAraciAdi();
                SpaceShip arac = findShipByName(aracAdi);
                if (arac != null && arac.getDurum().equals("Bekliyor") && arac.getCikis_gezegeni().equals(p.getGezegen_adi()))
                {
                    nufus++;
                }
                else if (arac != null && arac.getDurum().equals("Vardı") && arac.getVaris_gezegeni().equals(p.getGezegen_adi()))
                {
                    nufus++;
                }
            }
            p.setNufus(nufus);
        }

        
        for (SpaceShip s : FileReader.spaceShips)
        {
            boolean aracBos = true;
            
            for (Human h : FileReader.humans)
            {
                if (h.getUzayAraciAdi().equals(s.getUzay_araci_adi()))
                {
                    aracBos = false;
                    break;
                }
            }
            if (aracBos)
            {
                s.setDurum("İMHA"); 
            }
        }
    }
    
	public static void VarisTarihi()
	{
        for(SpaceShip s : FileReader.spaceShips)
        {
        	String cikisGezegeni = s.getCikis_gezegeni();
        	LocalDate cikisGezegeniTarih = getPlanetDate(cikisGezegeni);
        	
        	long aralik = ChronoUnit.DAYS.between(cikisGezegeniTarih, s.getCikis_tarihi());
        	int kalanSaat = s.getKalanSaat();
        	
            LocalDate varisGezegeniTarih = getPlanetDate(s.getVaris_gezegeni());
            int varisGezegeniGun = getPlanetDay(s.getVaris_gezegeni());
            
            long digerGezegendeGececekToplamSure = kalanSaat+aralik*getPlanetDay(cikisGezegeni);
            System.out.println("Kontrol Değeri: " + digerGezegendeGececekToplamSure);
            long hesap = digerGezegendeGececekToplamSure/varisGezegeniGun;
            varisGezegeniTarih = varisGezegeniTarih.plusDays(hesap);
            s.setVarisTarihi(varisGezegeniTarih);
        }
	}
	

    private static LocalDate getPlanetDate(String gezegenAdi)
    {
        for (Planet p : FileReader.planets)
        {
            if (p.getGezegen_adi().equals(gezegenAdi))
            {
                return p.getGezegendeki_tarih(); 
            }
        }
        return null;
    }

    private static int getPlanetDay(String name)
    {
    	for(Planet p : FileReader.planets)
    	{
    		if(p.getGezegen_adi().equals(name))
    		{
    			return p.getGunun_kac_saat_oldugu();
    		}
    	}
    	return 0;
    }
    
    private static SpaceShip findShipByName(String name)
    {
        for (SpaceShip s : FileReader.spaceShips)
        {
            if (s.getUzay_araci_adi().equals(name))
            {
                return s;  
            }
        }
        return null;
    }
}
