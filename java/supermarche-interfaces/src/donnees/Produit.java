package donnees;

import logique.Comptable;
import logique.Pesable;

import java.io.Serializable;

public abstract class Produit implements Cloneable {
    final protected int volume;
    protected double poids;

    public Produit(int volume, double poids) {
        this.volume = volume;
        this.poids = poids;
    }

    public int getVolume() {
        return volume;
    }

    public double getPoids() {
        return poids;
    }

    public void setPoids(double poids) {
        this.poids = poids;
    }

    public Object clone() {
        try {
            return super.clone();
        } catch (CloneNotSupportedException e) {
            return null;
        }
    }
}
