package logique;

public interface Comptable {

    public default int nombreDUnite(){
        return 1;
    }

    public default boolean isCompatble(){
        return true;
    }

    public double prixParUnite();
}
