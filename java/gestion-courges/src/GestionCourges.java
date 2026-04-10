import java.util.ArrayList;
import java.util.List;

/*
 * Gestion d'un catalogue de courges dans une ferme.
 * Permet d'enregistrer, rechercher, modifier et afficher les courges
 * quelle que soit leur espece (Potiron, Butternut, ...).
 */
public class GestionCourges {

    private static final List<Courge> courges = new ArrayList<>();

    /** Ajoute une courge au catalogue. */
    public static void enregistrerCourge(Courge courge) {
        courges.add(courge);
    }

    /** Retourne la courge a l'emplacement donne, ou null si aucune trouvee. */
    public static Courge rechercheEspece(int numeroEmplacement) {
        for (Courge c : courges) {
            if (c.getNumeroEmplacement() == numeroEmplacement) {
                System.out.println("Emplacement " + numeroEmplacement + " -> " + c.getClass().getSimpleName());
                return c;
            }
        }
        System.out.println("Aucune courge trouvee a l'emplacement " + numeroEmplacement);
        return null;
    }

    /** Modifie le poids de la courge a l'emplacement donne.
     *  Retourne true si l'operation a reussi, false sinon. */
    public static boolean changerPoids(int numeroEmplacement, double nouveauPoids) {
        for (Courge c : courges) {
            if (c.getNumeroEmplacement() == numeroEmplacement) {
                c.setPoids(nouveauPoids);
                return true;
            }
        }
        System.out.println("Aucune courge a l'emplacement " + numeroEmplacement);
        return false;
    }

    public static List<Courge> getCourges() {
        return courges;
    }

    /** Retourne le prix total de toutes les courges du catalogue. */
    public static double getPrixTotal() {
        double total = 0;
        for (Courge c : courges) {
            total += c.getPrixTotal();
        }
        return total;
    }

    /** Retourne le prix total uniquement des courges a vendre. */
    public static double getPrixAVendre() {
        double total = 0;
        for (Courge c : courges) {
            if (c.isAVendre()) {
                total += c.getPrixTotal();
            }
        }
        return total;
    }

    /** Affiche toutes les courges du catalogue. */
    public static void afficherToutes() {
        System.out.println("========== Toutes les courges ==========");
        int i = 1;
        for (Courge c : courges) {
            System.out.println("  " + i + ". " + c);
            i++;
        }
        System.out.printf("Prix total du catalogue : %.2f EUR%n", getPrixTotal());
        System.out.println();
    }

    /** Affiche uniquement les courges a vendre. */
    public static void afficherAVendre() {
        System.out.println("========== Courges a vendre ==========");
        int i = 1;
        for (Courge c : courges) {
            if (c.isAVendre()) {
                System.out.println("  " + i + ". " + c);
                i++;
            }
        }
        System.out.printf("Prix total a vendre : %.2f EUR%n", getPrixAVendre());
        System.out.println();
    }
}
