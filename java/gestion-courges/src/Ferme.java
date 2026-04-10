/*
 * Demonstration de la gestion de courges.
 * Utilise le polymorphisme : Potiron et Butternut sont stockes
 * dans la meme liste de Courge, et le prix est calcule correctement
 * pour chacun grace au dispatch dynamique de getPrixTotal().
 */
public class Ferme {

    public static void main(String[] args) {
        GestionCourges.enregistrerCourge(new Butternut(3, true));
        GestionCourges.enregistrerCourge(new Butternut(4, false));
        GestionCourges.enregistrerCourge(new Potiron(5, true));
        GestionCourges.enregistrerCourge(new Potiron(6, true));

        GestionCourges.rechercheEspece(6);
        System.out.println();

        GestionCourges.afficherToutes();
        GestionCourges.afficherAVendre();

        /* Demonstration : modifier le poids d'une courge et recalculer le prix. */
        System.out.println("Modification du poids de la courge a l'emplacement 5 (Potiron)...");
        GestionCourges.changerPoids(5, 7.2);
        GestionCourges.afficherToutes();
    }
}
