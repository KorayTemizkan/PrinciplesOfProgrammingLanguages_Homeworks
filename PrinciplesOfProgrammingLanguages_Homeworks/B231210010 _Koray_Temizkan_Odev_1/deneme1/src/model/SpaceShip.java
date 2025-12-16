/** 
* 
* @KorayTemizkan Yazar adı ve mail 
* @27.04.025 Programın yazıldığı tarih 
* <p> 
*  Uzay aracı sınıfının yazıldığı bölüm
* </p> 
*/ 
package model;

import java.time.LocalDate;

public class SpaceShip
{
    private String uzay_araci_adi;
    private String cikis_gezegeni;
    private String varis_gezegeni;
    private LocalDate cikis_tarihi;
    private LocalDate varisTarihi;
    private String durum;
    private int kalanSaat;

    public SpaceShip(String uzay_araci_adi, String cikis_gezegeni, String varis_gezegeni, LocalDate cikis_tarihi, int mesafe_saat_olarak)
    {
        this.uzay_araci_adi = uzay_araci_adi;
        this.cikis_gezegeni = cikis_gezegeni;
        this.varis_gezegeni = varis_gezegeni;
        this.cikis_tarihi = cikis_tarihi;

        this.durum = "Bekliyor";      
        this.kalanSaat = mesafe_saat_olarak; 
        this.varisTarihi = null;    
    }

    public String getDurum()
    {
        return durum;
    }

    public void setDurum(String durum)
    {
        this.durum = durum;
    }

    public String getUzay_araci_adi()
    {
        return uzay_araci_adi;
    }

    public String getCikis_gezegeni()
    {
        return cikis_gezegeni;
    }

    public String getVaris_gezegeni()
    {
        return varis_gezegeni;
    }

    public LocalDate getCikis_tarihi()
    {
        return cikis_tarihi;
    }

    public int getKalanSaat()
    {
        return kalanSaat;
    }

    public void setKalanSaat(int kalanSaat)
    {
        this.kalanSaat = kalanSaat;
    }

    public LocalDate getVarisTarihi()
    {
        return varisTarihi;
    }

    public void setVarisTarihi(LocalDate varisTarihi)
    {
        this.varisTarihi = varisTarihi;
    }

    public void Control()
    {
        System.out.println("Uzay Aracı Adı: " + uzay_araci_adi);
        System.out.println("Çıkış Gezegeni: " + cikis_gezegeni);
        System.out.println("Varış Gezegeni: " + varis_gezegeni);
        System.out.println("Çıkış Tarihi: " + cikis_tarihi);
        System.out.println("Durum: " + durum);
        System.out.println("Kalan Saat: " + kalanSaat);
        System.out.println("Varış Tarihi: " + (varisTarihi != null ? varisTarihi : "Hesaplanmadı"));
        System.out.println("--------------------------");
    }
}
