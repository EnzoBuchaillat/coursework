public class Chien extends Mammifere implements Raisonnement, Deplacement {

    public Chien(String nom) {
        super(nom);
    }

    @Override
    public void reflechir() {
        System.out.println("Je pense a un os bien juteux");
    }

    @Override
    public void seDeplacer() {
        System.out.println("Je me deplace a quatre pattes en remuant la queue");
    }

    @Override
    public String toString() {
        return super.toString() + " Je suis un chien";
    }
}
