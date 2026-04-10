package bataille;
import java.util.*;

public class TestExceptions {
    public static void main(String[] args){
        PaquetCartes paquet52 = new PaquetCartes(52);
        for (Couleurs couleur : Couleurs.values()){
            for (Hauteurs hauteur : Hauteurs.values()){
                paquet52.ajouter(new Carte(couleur, hauteur));
            }
        }
        for (int i = 0; i < 5; i++){
            paquet52.melanger();
        }
        Scanner scanner = new Scanner(System.in);
        int n =-1;

        while (n != 0){
            System.out.println("[" + paquet52.getNbCartes() + "]. Saisir le nombre des cartes à retirer du jeu (0 pour quitter): ");
            n = scanner.nextInt();
            if (n == 0) break;

            PaquetCartes temp = new PaquetCartes(52);
            try {
                for (int i = 0; i < n; i++) {
                    temp.ajouter(paquet52.tirerCarteDessus());
                }
                System.out.println(n + " cartes retirées:\n" + temp);
            }catch (ExceptionDeTasVide e){
                System.out.println("ExceptionDeTasVide: Attention, Vous demandez un nombre > à ce qui est existe dans le tas!!!");
                while(!temp.estPaquetVide()){
                    try { paquet52.mettreCarteDessous(temp.tirerCarteDessus()); }
                    catch (ExceptionDeTasVide ignored) {}
                }
            }
        }

        PaquetCartes paquet32 = new PaquetCartes(32);
        for (Couleurs c : Couleurs.values()){
            for (Hauteurs h : Hauteurs.values()){
                if(  h != Hauteurs.DEUX && h != Hauteurs.TROIS && h != Hauteurs.QUATRE && h != Hauteurs.CINQ && h != Hauteurs.SIX){
                    paquet32.ajouter(new Carte(c, h));
                }
            }
        }
        try {
            paquet32.ajouter(new Carte(Couleurs.COEUR, Hauteurs.DEUX));
        } catch (ExceptionDeCarteInvalide e) {
            System.out.println("Erreur 32 carte : " + e.getMessage());
        }

        try {
            paquet52.mettreCarteDessous(new Carte(Couleurs.TREFLE, Hauteurs.DEUX));
        } catch (ExceptionDeCarteInvalide e) {
            System.out.println("Erreur doublon 52 cartes : " + e.getMessage());
        }

        scanner.close();
    }
}
