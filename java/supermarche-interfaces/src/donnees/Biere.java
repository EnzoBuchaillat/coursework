package donnees;

public class Biere extends Boisson {
    public double prixParBouteille = 3.3;
    final public double tauxDAlcool;

    public Biere(int volume, double poids, double tauxDAlcool) {
        super(volume, poids);
        this.tauxDAlcool = tauxDAlcool;
    }

    public Biere(int volume, double poids) {
        super(volume, poids);
        this.tauxDAlcool = 5.0;
    }

    public double getPrixParBouteille() {
        return prixParBouteille;
    }

    public void setPrixParBouteille(double prixParBouteille) {
        this.prixParBouteille = prixParBouteille;
    }

    public double getTauxDAlcool() {
        return tauxDAlcool;
    }

    @Override
    public int nombreDUnite() {
        return super.nombreDUnite();
    }

    @Override
    public double prixParUnite() {
        return prixParBouteille;
    }
}
