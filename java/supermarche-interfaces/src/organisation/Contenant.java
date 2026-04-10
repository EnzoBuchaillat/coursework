package organisation;

import donnees.Produit;
import logique.TypeDeContenant;

import java.util.ArrayList;
import java.util.List;

public class Contenant {
    public final TypeDeContenant type;
    public int volumeActuel;
    public double poidsActuel;
    final List<Produit> contenu = new ArrayList<>();

    public Contenant(TypeDeContenant type) {
        this.type = type;
    }


    public List<Produit> getContenu() {
        return contenu;
    }

    public TypeDeContenant getType() {
        return type;
    }

    public int getVolumeActuel() {
        return volumeActuel;
    }

    public void setVolumeActuel(int volumeActuel) {
        this.volumeActuel = volumeActuel;
    }

    public double getPoidsActuel() {
        return poidsActuel;
    }

    public void setPoidsActuel(double poidsActuel) {
        this.poidsActuel = poidsActuel;
    }
}
