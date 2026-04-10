package bataille;

import java.util.Iterator;
import java.util.ArrayList;
import java.util.Random;

/**
 * gere un paquet de cartes
 */

public class PaquetCartes {
    private ArrayList<Carte> paquet;
    private int tailleMax;

    /**
     * ajoute une carte au paquet
     * @param c  une carte
     */
    public void ajouter(Carte c){
        verifierValiditeCarte(c);
        this.paquet.add(c);
    }

    /**
     * cree un paquet vide
     */

    public PaquetCartes(int tailleMax) {
        if(tailleMax != 32 && tailleMax != 52){
            throw new IllegalArgumentException("La taille du paquet doit être de 32 ou 52 cartes.");
        }
        this.paquet = new ArrayList<Carte>();
        this.tailleMax = tailleMax;
    }

    private void verifierValiditeCarte(Carte c){
        if (paquet.contains(c)){
            throw new ExceptionDeCarteInvalide("La carte " + c + " est déjà dans le paquet !");
        }
        if(tailleMax == 32) {
            Hauteurs h = c.getHauteur();
            if(h == Hauteurs.DEUX || h == Hauteurs.TROIS || h == Hauteurs.QUATRE || h == Hauteurs.CINQ || h == Hauteurs.SIX){
                throw new ExceptionDeCarteInvalide("Carte invalide pour un paquet de 32 cartes !");
            }
        }
    }

    /**
     * @return une chaine de caractères contenant la description de l'ensemble des cartes du paquet.
     */
    @Override
    public String toString() {
        String s = "";
        if (paquet.size() != 0){
            for (int i = 0; i < paquet.size(); i++) {
                s += " " + paquet.get(i) + ", ";
                if ((i % 4) == 3) s += "\n";
            }
        }
        return s;
    }

    /**
     * mélange un paquet de cartes
     */
    public void melanger(){
        int nbcartes = paquet.size();
        Random rand = new Random();
        int nbmelange=nbcartes*10;

        for (int i=0; i<nbmelange; i++){
            int position = rand.nextInt(nbcartes);
            Carte c=paquet.remove(position);
            paquet.add(c);
        }
    }

    /**
     *
     * @return le nombre de cartes du paquet
     */
    public int getNbCartes(){
        return paquet.size();
    }

    /**
     *
     * @return true si le paquet est vide, false sinon
     */
    public boolean estPaquetVide(){
        return paquet.size()==0;
    }

    /**
     *
     * @return la carte du dessus du paquet. La carte est supprimee du paquet.
     */
    public Carte tirerCarteDessus() throws ExceptionDeTasVide {
        if(estPaquetVide()){
            throw new ExceptionDeTasVide("Le paquet est vide !");
        }
        return paquet.remove(0);

    }

    /**
     * ajoute une carte en dessous du paquet
     * @param c  une carte
     */
    public void mettreCarteDessous(Carte c){
        verifierValiditeCarte(c);
        paquet.add(c);
    }
}
