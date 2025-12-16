/** 
* 
* @KorayTemizkan Yazar adı ve mail 
* @27.04.025 Programın yazıldığı tarih 
* <p> 
*  Display(ekran çıktısı) yazıldığı sınıf
* </p> 
*/ 

package main;

import file.FileReader;
import model.Human;
import model.Planet;
import model.SpaceShip;
import util.Time;
import java.time.LocalDate;
import java.time.format.DateTimeFormatter;

public class Simulation
{
    private static final DateTimeFormatter DATE_FORMATTER = DateTimeFormatter.ofPattern("dd.MM.yyyy");

    public static void Display()
    {
        System.out.println("Gezegenler:\n");

        System.out.print("        ");
        for (Planet p : FileReader.planets)
        {
            System.out.printf("--- %-1s ---      ", p.getGezegen_adi());
        }
        System.out.println();

        System.out.print("Tarih   ");
        for (Planet p : FileReader.planets)
        {
            if (p.getGezegendeki_tarih() instanceof java.time.LocalDate)
            {
                System.out.printf("%-15s", ((java.time.LocalDate) p.getGezegendeki_tarih()).format(DATE_FORMATTER));
            }
            
            else
            {
                System.out.printf("%-16s", p.getGezegendeki_tarih());
            }
        }
        System.out.println();

        System.out.print("Nüfus       ");
        for (Planet p : FileReader.planets)
        {
            System.out.printf("%-15d", p.getNufus());
        }
        System.out.println("\n");

        System.out.println("Uzay Araclari:");
        System.out.printf("%-10s %-10s %-8s %-8s %-18s %-20s\n",
                          "Araç Adı", "Durum", "Çıkış", "Varış", "Hedefe Kalan Saat", "Hedefe Varacağı Tarih");
       
        for (SpaceShip s : FileReader.spaceShips)
        {
            String kalanSaat = s.getDurum().equals("İMHA") ? "--" : String.valueOf(s.getKalanSaat());
            String varisTarihi;

            if (s.getDurum().equals("İMHA") || s.getVarisTarihi() == null)
            {
                varisTarihi = "--";  
            }
            
            else
            {
                varisTarihi = s.getVarisTarihi().format(DATE_FORMATTER);
            }

            System.out.printf("%-10s %-10s %-8s %-8s %-18s %-20s\n",
                    s.getUzay_araci_adi(), s.getDurum(), s.getCikis_gezegeni(), s.getVaris_gezegeni(),
                    kalanSaat, varisTarihi);
        }
    }
}