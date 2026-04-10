package donnees;

import logique.Comptable;

public class Banane extends FruitOuLegume implements Comptable {
    public double prixParKG = 3.99;

    public Banane(int volume, double poids) {
        super(volume, poids);
    }

    @Override
    public double poids() {
        return poids;
    }

    public double getPrixParKG() {
        return prixParKG;
    }

    public void setPrixParKG(double prixParKG) {
        this.prixParKG = prixParKG;
    }

    public double prixParKG(){
        return prixParKG*poids;
    }

    @Override
    public int nombreDUnite() {
        return Comptable.super.nombreDUnite();
    }

    @Override
    public double prixParUnite() {
        return prixParKG/poids;
    }
}
