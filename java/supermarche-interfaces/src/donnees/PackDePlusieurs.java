package donnees;

import logique.Comptable;

import java.util.ArrayList;
import java.util.List;

public class PackDePlusieurs {
    public int nombreDUnite;
    List<Produit>  produits = new ArrayList<>();

    public PackDePlusieurs(int nombreDUnite, Produit produit) {
        this.nombreDUnite = nombreDUnite;
        Boolean result = produit instanceof Comptable;
        if(!result) {
            throw new IllegalArgumentException();
        }
        else{
            for(int i = 0; i <= nombreDUnite; i++){}
            Produit CopieProduit = (Produit) produit.clone();
        }
    }

    public int getNombreDUnite() {
        return nombreDUnite;
    }

    public void setNombreDUnite(int nombreDUnite) {
        this.nombreDUnite = nombreDUnite;
    }

    public List<Produit> getProduits() {
        return produits;
    }

    public void setProduits(List<Produit> produits) {
        this.produits = produits;
    }

    public void ajouter(Produit produit){
        produits.add(produit);
    }
}
