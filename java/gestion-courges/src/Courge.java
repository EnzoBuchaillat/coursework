/*
 * Classe de base Courge : represente un legume dans la ferme.
 * Les sous-classes (Potiron, Butternut) definissent leurs propres valeurs par defaut.
 */
public class Courge {
    protected double poids;
    protected int numeroEmplacement;
    protected boolean aVendre;
    protected double prixAuKilo;

    public Courge(double poids, int numeroEmplacement, boolean aVendre, double prixAuKilo) {
        this.poids = poids;
        this.numeroEmplacement = numeroEmplacement;
        this.aVendre = aVendre;
        this.prixAuKilo = prixAuKilo;
    }

    public Courge(int numeroEmplacement, boolean aVendre) {
        this.numeroEmplacement = numeroEmplacement;
        this.aVendre = aVendre;
    }

    /** Calcule le prix total de la courge (poids * prix au kg). */
    public double getPrixTotal() {
        return poids * prixAuKilo;
    }

    public double getPoids() {
        return poids;
    }

    public void setPoids(double poids) {
        this.poids = poids;
    }

    public int getNumeroEmplacement() {
        return numeroEmplacement;
    }

    public boolean isAVendre() {
        return aVendre;
    }

    public double getPrixAuKilo() {
        return prixAuKilo;
    }

    @Override
    public String toString() {
        return String.format("%s - emplacement %d, poids %.1f kg, %.2f EUR/kg, total %.2f EUR [%s]",
                getClass().getSimpleName(),
                numeroEmplacement,
                poids,
                prixAuKilo,
                getPrixTotal(),
                aVendre ? "a vendre" : "pas a vendre");
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;

        Courge c = (Courge) o;
        return Double.compare(c.prixAuKilo, prixAuKilo) == 0
                && Double.compare(c.poids, poids) == 0
                && numeroEmplacement == c.numeroEmplacement
                && aVendre == c.aVendre;
    }

    @Override
    public int hashCode() {
        int result = Double.hashCode(poids);
        result = 31 * result + numeroEmplacement;
        result = 31 * result + Boolean.hashCode(aVendre);
        result = 31 * result + Double.hashCode(prixAuKilo);
        return result;
    }
}
