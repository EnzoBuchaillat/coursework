/*
 * Potiron : sous-classe de Courge avec un poids par defaut de 5 kg et un prix de 2 EUR/kg.
 */
public class Potiron extends Courge {

    public Potiron(double poids, int numeroEmplacement, boolean aVendre, double prixAuKilo) {
        super(poids, numeroEmplacement, aVendre, prixAuKilo);
    }

    public Potiron(int numeroEmplacement, boolean aVendre) {
        super(numeroEmplacement, aVendre);
        this.poids = 5.0;
        this.prixAuKilo = 2.0;
    }
}
