package logique;

public interface Pesable {

    public double poids();

    public double prixParKG();

    public default boolean isPesable (){
        return true;
    }
}
