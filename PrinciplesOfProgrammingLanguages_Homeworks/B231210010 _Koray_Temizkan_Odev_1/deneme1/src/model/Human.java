/** 
* 
* @KorayTemizkan Yazar adı ve mail 
* @27.04.025 Programın yazıldığı tarih 
* <p> 
*  İnsan sınıfının yazıldığı bölüm
* </p> 
*/ 
package model;

public class Human
{
	private String isim;
	private int yas;
	private int kalan_omur;
	private String bulundugu_uzay_araci_adi;
	
	public Human(String isim, int yas, int kalan_omur, String bulundugu_uzay_araci_adi)
	{
		this.isim = isim;
		this.yas = yas;
		this.kalan_omur = kalan_omur;
		this.bulundugu_uzay_araci_adi = bulundugu_uzay_araci_adi;
	}
	
	public String getIsım()
	{
		return isim;
	}
	
	public int getYas()
	{
		return yas;
	}
	
	public void setKalanOmur(int kalan_omur)
	{
	    this.kalan_omur = kalan_omur;
	}

	public int getKalanOmur()
	{
		return kalan_omur;
	}
	
	public String getUzayAraciAdi()
	{
		return bulundugu_uzay_araci_adi;
	}
	
	public void Control()
	{
		System.out.println(isim);
		System.out.println(yas);
		System.out.println(kalan_omur);
		System.out.println(bulundugu_uzay_araci_adi);
	}
}