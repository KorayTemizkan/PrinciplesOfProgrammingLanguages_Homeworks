/** 
* 
* @KorayTemizkan Yazar adı ve mail 
* @27.04.025 Programın yazıldığı tarih 
* <p> 
*  Ana programın çalıştırıldığı sınıf
* </p> 
*/ 
package main;

import file.FileReader;  
import util.Time; 
import model.SpaceShip;
import java.io.IOException;

public class App
{
    public static void main(String[] args)
    {
        FileReader.ReadHuman();
        FileReader.ReadSpaceShips();
        FileReader.ReadPlanets();
        Time.VarisTarihi();

        while (true)
        {
        	clear();
            Time.advanceOneHour();  
            Simulation.Display();

            try
            {
                Thread.sleep(1);  
            }
            catch (InterruptedException e)
            {
                e.printStackTrace();
            }

            if (isSimulationFinished())
            {
                System.out.println("Simülasyon tamamlandı!");
                break;
            }
        }
    }
    

    private static boolean isSimulationFinished()
    {
        for (SpaceShip ship : FileReader.spaceShips)
        {
            if (ship.getDurum().equals("Bekliyor") || ship.getDurum().equals("Yolda"))
            {
                return false;
            }
        }
        return true;  
    }


    private static void clear()
    {
        try
        {
            if (System.getProperty("os.name").contains("Windows"))
            {
                new ProcessBuilder("cmd", "/c", "cls").inheritIO().start().waitFor();
            }
            
            else
            {
                Runtime.getRuntime().exec("clear");
            }
        }
        
        catch (IOException | InterruptedException ex)
        {
            ex.printStackTrace();
        }
    }
}
