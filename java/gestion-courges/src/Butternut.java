/*
 * Butternut : sous-classe de Courge avec un poids par defaut de 2.5 kg et un prix de 3 EUR/kg.
 */
public class Butternut extends Courge {

    public Butternut(double poids, int numeroEmplacement, boolean aVendre, double prixAuKilo) {
        super(poids, numeroEmplacement, aVendre, prixAuKilo);
    }

    public Butternut(int numeroEmplacement, boolean aVendre) {
        super(numeroEmplacement, aVendre);
        this.poids = 2.5;
        this.prixAuKilo = 3.0;
    }
}
