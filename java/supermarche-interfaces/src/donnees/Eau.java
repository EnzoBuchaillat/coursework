package donnees;

public class Eau extends Boisson {
    private double prixParBouteille = 1.5;
    private final boolean plate;

    public Eau(int volume, double poids, boolean plate) {
        super(volume, poids);
        this.plate = plate;
    }

    public Eau(int volume, double poids) {
        this(volume, poids, false);
    }

    public double getPrixParBouteille() {
        return prixParBouteille;
    }

    public void setPrixParBouteille(double prixParBouteille) {
        this.prixParBouteille = prixParBouteille;
    }

    public boolean isPlate() {
        return plate;
    }

    @Override
    public double prixParUnite() {
        return prixParBouteille;
    }
}
