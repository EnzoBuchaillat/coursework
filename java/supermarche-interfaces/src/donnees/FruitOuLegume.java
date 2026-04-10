package donnees;

import logique.Pesable;
import logique.Comptable;

public abstract class FruitOuLegume extends Produit implements Pesable{
    public FruitOuLegume(int volume, double poids) {
        super(volume, poids);
    }
}
