/** 
* 
* @KorayTemizkan Yazar adı ve mail 
* @27.04.025 Programın yazıldığı tarih 
* <p> 
*  Dosyadan okuma yazma işlemlerinin yapıldığı sınıf
* </p> 
*/ 
package file;

import model.Human;
import model.SpaceShip;
import model.Planet;

import java.time.LocalDate;
import java.time.format.DateTimeFormatter;
import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;
import java.util.ArrayList;
import java.io.InputStream;

public class FileReader
{
    public static ArrayList<Human> humans = new ArrayList<>();
    public static ArrayList<SpaceShip> spaceShips = new ArrayList<>();
    public static ArrayList<Planet> planets = new ArrayList<>();

    public static void ReadHuman()
    {
        humans.clear();
        try
        {
            File humanObj = new File("Kisiler.txt");
            Scanner myReader = new Scanner(humanObj);

            while (myReader.hasNextLine())
            {
                String data = myReader.nextLine();
                String[] pieces = data.split("#");

                String isim = pieces[0];
                int yas = Integer.parseInt(pieces[1]);
                int kalan_omur = Integer.parseInt(pieces[2]);
                String bulundugu_uzay_araci_adi = pieces[3];

                Human h = new Human(isim, yas, kalan_omur, bulundugu_uzay_araci_adi);
                humans.add(h);
            }

            myReader.close();
        }
        catch (FileNotFoundException e)
        {
            System.out.println("An error occurred.");
            e.printStackTrace();
        }
    }

    public static void ReadSpaceShips()
    {
        try
        {
            File spaceShipObj = new File("Araclar.txt");
            Scanner myReader = new Scanner(spaceShipObj);

            while (myReader.hasNextLine())
            {
                String data = myReader.nextLine();
                String[] pieces = data.split("#");

                String uzay_araci_adi = pieces[0];
                String cikis_gezegeni = pieces[1];
                String varis_gezegeni = pieces[2];

                String cikis_tarihi_str = pieces[3];
                cikis_tarihi_str = cikis_tarihi_str.replaceAll("(?<=^|\\.)\\d(?!\\d)", "0$0");

                DateTimeFormatter formatter = DateTimeFormatter.ofPattern("dd.MM.yyyy");
                LocalDate cikis_tarihi = LocalDate.parse(cikis_tarihi_str, formatter);

                int mesafe_saat_olarak = Integer.parseInt(pieces[4]);

                SpaceShip s = new SpaceShip(uzay_araci_adi, cikis_gezegeni, varis_gezegeni, cikis_tarihi, mesafe_saat_olarak);
                spaceShips.add(s);
            }

            myReader.close();
        }
        catch (FileNotFoundException e)
        {
            System.out.println("An error occurred.");
            e.printStackTrace();
        }
    }

    public static void ReadPlanets()
    {
        try
        {
            File planetsObj = new File("Gezegenler.txt");
            Scanner myReader = new Scanner(planetsObj);

            while (myReader.hasNextLine())
            {
                String data = myReader.nextLine();
                String[] pieces = data.split("#");

                String gezegen_adi = pieces[0];
                int gunun_kac_saat_oldugu = Integer.parseInt(pieces[1]);

                String gezegendeki_tarih_str = pieces[2];
                gezegendeki_tarih_str = gezegendeki_tarih_str.replaceAll("(?<=^|\\.)\\d(?!\\d)", "0$0");

                DateTimeFormatter formatter = DateTimeFormatter.ofPattern("dd.MM.yyyy");
                LocalDate gezegendeki_tarih = LocalDate.parse(gezegendeki_tarih_str, formatter);

                Planet p = new Planet(gezegen_adi, gunun_kac_saat_oldugu, gezegendeki_tarih);
                planets.add(p);
            }

            myReader.close();
        }
        catch (FileNotFoundException e)
        {
            System.out.println("An error occurred.");
            e.printStackTrace();
        }
    }
}
