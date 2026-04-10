package donnees;

public class PommeDeTerre extends FruitOuLegume{
    public double prixParKG = 2.99;

    public PommeDeTerre(int volume, double poids) {
        super(volume, poids);
    }

    @Override
    public Cloneable clone() {
        return null;
    }

    @Override
    public double poids() {
        return poids;
    }

    @Override
    public double prixParKG() {
        return prixParKG*poids;
    }
}
