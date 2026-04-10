package org.example;

import javafx.application.Application;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.TextField;
import javafx.scene.layout.HBox;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;

public class Main extends Application {

    // --- LA LOGIQUE MÉTIER (Ton ancien exo Java) ---
    private double solde = 500.0; // Solde de départ

    // Méthode pour retirer avec gestion d'exception
    private void retirer(double montant) throws Exception {
        if (montant <= 0) {
            throw new Exception("Le montant doit être supérieur à 0 !");
        }
        if (montant > solde) {
            throw new Exception("Fonds insuffisants !");
        }
        solde -= montant;
    }

    // Méthode pour déposer avec gestion d'exception
    private void deposer(double montant) throws Exception {
        if (montant <= 0) {
            throw new Exception("Le montant doit être supérieur à 0 !");
        }
        solde += montant;
    }


    // --- L'INTERFACE GRAPHIQUE (JavaFX) ---
    @Override
    public void start(Stage primaryStage) {

        // 1. Création des éléments visuels
        Label titreLabel = new Label("Mon Compte Bancaire");

        Label soldeLabel = new Label();
        mettreAJourAffichageSolde(soldeLabel); // On affiche le solde initial
        soldeLabel.getStyleClass().add("texte-solde"); // Application de la classe CSS

        TextField montantInput = new TextField();
        montantInput.setPromptText("Entrez un montant...");
        montantInput.getStyleClass().add("champ-montant");

        Button btnDeposer = new Button("Déposer (+)");
        btnDeposer.getStyleClass().addAll("bouton-banque", "bouton-depot");

        Button btnRetirer = new Button("Retirer (-)");
        btnRetirer.getStyleClass().addAll("bouton-banque", "bouton-retrait");

        Label messageSaisi = new Label("Bienvenue !"); // Label pour afficher les erreurs ou succès

        // 2. Création des interactions (Les événements)
        btnDeposer.setOnAction(e -> {
            try {
                // On essaie de transformer le texte en nombre à virgule (double)
                double montant = Double.parseDouble(montantInput.getText());

                // On appelle la méthode métier
                deposer(montant);

                // Si ça réussit, on met à jour le visuel
                mettreAJourAffichageSolde(soldeLabel);
                afficherMessage(messageSaisi, "Dépôt de " + montant + " € effectué.", true);
                montantInput.clear();

            } catch (NumberFormatException ex) {
                // Si l'utilisateur a tapé "ABC" au lieu d'un nombre
                afficherMessage(messageSaisi, "Erreur : Veuillez entrer un nombre valide.", false);
            } catch (Exception ex) {
                // Si la méthode deposer() a jeté notre exception personnalisée
                afficherMessage(messageSaisi, "Erreur : " + ex.getMessage(), false);
            }
        });

        btnRetirer.setOnAction(e -> {
            try {
                double montant = Double.parseDouble(montantInput.getText());
                retirer(montant);
                mettreAJourAffichageSolde(soldeLabel);
                afficherMessage(messageSaisi, "Retrait de " + montant + " € effectué.", true);
                montantInput.clear();

            } catch (NumberFormatException ex) {
                afficherMessage(messageSaisi, "Erreur : Veuillez entrer un nombre valide.", false);
            } catch (Exception ex) {
                afficherMessage(messageSaisi, "Erreur : " + ex.getMessage(), false);
            }
        });

        // 3. Assemblage de la fenêtre
        HBox boxBoutons = new HBox(15, btnDeposer, btnRetirer);
        boxBoutons.setAlignment(Pos.CENTER);

        VBox root = new VBox(20); // Espacement de 20 entre chaque élément
        root.getStyleClass().add("fond-application");
        root.getChildren().addAll(titreLabel, soldeLabel, montantInput, boxBoutons, messageSaisi);

        Scene scene = new Scene(root, 400, 350);

        // 4. On relie le fichier CSS à notre scène
        try {
            String cssPath = getClass().getResource("/style.css").toExternalForm();
            scene.getStylesheets().add(cssPath);
        } catch (NullPointerException e) {
            System.out.println("Attention : Fichier style.css introuvable dans le dossier resources.");
        }

        primaryStage.setTitle("App Banque");
        primaryStage.setScene(scene);
        primaryStage.show();
    }

    // --- MÉTHODES UTILITAIRES POUR LE VISUEL ---
    private void mettreAJourAffichageSolde(Label label) {
        // String.format permet d'afficher le solde avec 2 chiffres après la virgule
        label.setText("Solde : " + String.format("%.2f", solde) + " €");
    }

    private void afficherMessage(Label label, String texte, boolean estSucces) {
        label.setText(texte);
        // On nettoie les anciennes classes de couleur
        label.getStyleClass().removeAll("message-erreur", "message-succes");
        // On applique la bonne couleur selon si c'est un succès ou une erreur
        if (estSucces) {
            label.getStyleClass().add("message-succes");
        } else {
            label.getStyleClass().add("message-erreur");
        }
    }

    public static void main(String[] args) {
        launch(args);
    }
}