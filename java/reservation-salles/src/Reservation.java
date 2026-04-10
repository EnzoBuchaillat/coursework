import java.util.ArrayList;
import java.util.List;

/*
 * Gestionnaire de reservations : centralise toutes les salles
 * et permet de chercher une salle libre par type et par horaire.
 */
public class Reservation {

    private static final List<Salle> salles = new ArrayList<>();

    public static void ajouterSalle(Salle salle) {
        salles.add(salle);
    }

    public static List<Salle> getSalles() {
        return salles;
    }

    /** Affiche toutes les salles enregistrees. */
    public static void afficherSalles() {
        System.out.println("=== Salles enregistrees ===");
        for (Salle salle : salles) {
            System.out.println("  - " + salle);
        }
    }

    /** Cherche une salle libre au creneau donne, du type demande.
     *  Retourne la premiere trouvee, ou null si aucune disponible. */
    public static Salle chercherSalleLibre(Type type, int horaire) throws HoraireIncorrect {
        for (Salle salle : salles) {
            if (salle.getType() == type && salle.estDisponible(horaire)) {
                return salle;
            }
        }
        return null;
    }

    /** Compte le nombre de salles d'un type donne. */
    public static int compterParType(Type type) {
        int total = 0;
        for (Salle salle : salles) {
            if (salle.getType() == type) {
                total++;
            }
        }
        return total;
    }
}
