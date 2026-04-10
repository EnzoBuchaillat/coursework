/*
 * Demonstration de la gestion de salles et de reservations.
 * Illustre la creation de salles, les reservations, la gestion
 * d'exceptions custom (HoraireIncorrect, SalleOccupee) et la
 * recherche de salles disponibles par type et horaire.
 */
public class Main {

    public static void main(String[] args) {
        Reservation.ajouterSalle(new Salle(Type.MACHINE, "2127"));
        Reservation.ajouterSalle(new Salle(Type.HYBRIDE, "2129"));
        Reservation.ajouterSalle(new Salle(Type.HYBRIDE, "2124"));
        Reservation.ajouterSalle(new Salle(Type.MACHINE, "2237"));
        Reservation.ajouterSalle(new Salle(Type.HYBRIDE, "1109"));
        Reservation.ajouterSalle(new Salle(Type.PLATE, "1106"));

        Reservation.afficherSalles();
        System.out.println();

        /* Quelques reservations : */
        try {
            Reservation.getSalles().get(0).reserver(8, "R2.04");
            Reservation.getSalles().get(0).reserver(9, "R3.01");
            Reservation.getSalles().get(1).reserver(14, "R2.07");
            System.out.println("Reservations effectuees avec succes.");
        } catch (HoraireIncorrect | SalleOccupee e) {
            System.err.println("Erreur : " + e.getMessage());
        }

        System.out.println();

        /* Tentative de reservation sur un creneau deja pris : doit echouer */
        try {
            Reservation.getSalles().get(0).reserver(8, "R1.03");
        } catch (SalleOccupee e) {
            System.out.println("Erreur attendue : " + e.getMessage());
        } catch (HoraireIncorrect e) {
            System.err.println("Erreur inattendue : " + e.getMessage());
        }

        /* Tentative avec un horaire invalide : doit echouer */
        try {
            Reservation.getSalles().get(0).reserver(22, "R1.03");
        } catch (HoraireIncorrect e) {
            System.out.println("Erreur attendue : " + e.getMessage());
        } catch (SalleOccupee e) {
            System.err.println("Erreur inattendue : " + e.getMessage());
        }

        System.out.println();

        /* Recherche d'une salle machine libre a 10h */
        try {
            Salle libre = Reservation.chercherSalleLibre(Type.MACHINE, 10);
            if (libre != null) {
                System.out.println("Salle machine libre a 10h : " + libre);
            } else {
                System.out.println("Aucune salle machine disponible a 10h");
            }
        } catch (HoraireIncorrect e) {
            System.err.println(e.getMessage());
        }

        System.out.println();
        System.out.println("Nombre de salles machines : " + Reservation.compterParType(Type.MACHINE));
        System.out.println("Nombre de salles plates   : " + Reservation.compterParType(Type.PLATE));
        System.out.println("Nombre de salles hybrides : " + Reservation.compterParType(Type.HYBRIDE));
    }
}
