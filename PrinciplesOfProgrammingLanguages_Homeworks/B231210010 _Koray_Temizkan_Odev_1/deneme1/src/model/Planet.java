/** 
* 
* @KorayTemizkan Yazar adı ve mail 
* @27.04.025 Programın yazıldığı tarih 
* <p> 
*  Gezegen sınıfının yazıldığı bölüm
* </p> 
*/ 
package model;

import java.time.LocalDate;

public class Planet
{
    private String gezegen_adi;
    private int gunun_kac_saat_oldugu;
    private LocalDate gezegendeki_tarih;
    private int simdikiSaat;
    private int nufus;

    public Planet(String gezegen_adi, int gunun_kac_saat_oldugu, LocalDate gezegendeki_tarih)
    {
        this.gezegen_adi = gezegen_adi;
        this.gunun_kac_saat_oldugu = gunun_kac_saat_oldugu;
        this.gezegendeki_tarih = gezegendeki_tarih;
        this.nufus = 0;
        this.simdikiSaat = 0;
    }

    public int getSimdiki_Saat()
    {
    	return simdikiSaat;
    }
    
    public void setSimdiki_Saat(int simdikiSaat)
    {
    	this.simdikiSaat = simdikiSaat;
    }
    
    public String getGezegen_adi()
    {
        return gezegen_adi;
    }
    
    public int getGunun_kac_saat_oldugu()
    {
        return gunun_kac_saat_oldugu;
    }

    public LocalDate getGezegendeki_tarih()
    {
        return gezegendeki_tarih;
    }
    
    public void setGezegendeki_tarih(LocalDate yeniTarih)
    {
        this.gezegendeki_tarih = yeniTarih;
    }
    
    public int getNufus()
    {
        return nufus;
    }
    
    public void setNufus(int nufus)
    {
        this.nufus = nufus;
    }

    public void Control()
    {
        System.out.println("Gezegen Adı: " + gezegen_adi);
        System.out.println("Günün Kaç Saat Olduğu: " + gunun_kac_saat_oldugu);
        System.out.println("Gezegendeki Tarih: " + gezegendeki_tarih);
        System.out.println("Nüfus: " + nufus);
        System.out.println("--------------------------");
    }
}
