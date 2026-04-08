#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int index;
    char ean[14];
    char name[50];
    double purchase_price; // Nákupní bez DPH
    double sale_price;     // Prodejní bez DPH
    int quantity;
    int vat_level;         // DPH v %
} Product;

Product *warehouse = NULL;
int product_count = 0;
const char *DB_FILE = "warehouse.csv";

// uložit do souboru

void save_to_file() {
    FILE *f = fopen(DB_FILE, "w");
    if (!f) return;
    for (int i = 0; i < product_count; i++) {
        fprintf(f, "%d;%s;%s;%.2f;%.2f;%d;%d\n",
                warehouse[i].index, warehouse[i].ean, warehouse[i].name,
                warehouse[i].purchase_price, warehouse[i].sale_price,
                warehouse[i].quantity, warehouse[i].vat_level);
    }
    fclose(f);
}

// načíst uložené produkty

void load_from_file() {
    FILE *f = fopen(DB_FILE, "r");
    if (!f) return;
    Product temp;
    while (fscanf(f, " %d;%13[^;];%49[^;];%lf;%lf;%d;%d\n",
           &temp.index, temp.ean, temp.name, &temp.purchase_price,
           &temp.sale_price, &temp.quantity, &temp.vat_level) == 7) {
        warehouse = realloc(warehouse, (product_count + 1) * sizeof(Product));
        warehouse[product_count] = temp;
        product_count++;
    }
    fclose(f);
}

// vypsat produkty

void show_products() {
    if (product_count == 0) {
        printf("Sklad je prazdny.\n");
        return;
    }
    printf("\nSeznam produktu:\n");
    for (int i = 0; i < product_count; i++) {
        printf("ID: %d | EAN: %s | Nazev: %s\n", warehouse[i].index, warehouse[i].ean, warehouse[i].name);
    }
}

// ukázat info o produktu

void show_product_info(int i) {
    double price_with_vat = warehouse[i].sale_price * (1 + (warehouse[i].vat_level / 100.0));
    printf("\n╔═══════════════════════════════════════╗\n");
    printf("║            DETAIL PRODUKTU            ║\n");
    printf("╚═══════════════════════════════════════╝\n");
    printf("ID: %d\n", warehouse[i].index);
    printf("EAN: %s\n", warehouse[i].ean);
    printf("Nazev: %s\n", warehouse[i].name);
    printf("Nakupni cena: %.2f Kc\n", warehouse[i].purchase_price);
    printf("Prodejni cena: %.2f Kc (bez DPH)\n", warehouse[i].sale_price);
    printf("DPH: %d%%\n", warehouse[i].vat_level);
    printf("Cena s DPH: %.2f Kc\n", price_with_vat);
    printf("Pocet kusu: %d\n", warehouse[i].quantity);
    printf("Celkova hodnota skladu (s DPH): %.2f Kc\n", price_with_vat * warehouse[i].quantity);
    printf("═══════════════════════════════════════\n");
}

// --- HLAVNÍ FUNKCE ---

void add_product() {
    warehouse = realloc(warehouse, (product_count + 1) * sizeof(Product));

    printf("Zadejte EAN: ");
    scanf("%13s", warehouse[product_count].ean);
    printf("Zadejte nazev: ");
    scanf("%49s", warehouse[product_count].name);
    printf("Nakupni cena (bez DPH): ");
    scanf("%lf", &warehouse[product_count].purchase_price);
    printf("Prodejni cena (bez DPH): ");
    scanf("%lf", &warehouse[product_count].sale_price);
    printf("Pocet kusu: ");
    scanf("%d", &warehouse[product_count].quantity);
    printf("DPH (%%): ");
    scanf("%d", &warehouse[product_count].vat_level);

    warehouse[product_count].index = product_count;
    product_count++;
    save_to_file();
    printf("\nProdukt pridan a ulozen do souboru!\n");
}

// vyhledat produkt podle názvu

void search_product_by_name() {
    char search_name[50];
    printf("Zadejte nazev k vyhledani: ");
    scanf("%49s", search_name);
    int found = 0;
    for (int i = 0; i < product_count; i++) {
        if (strstr(warehouse[i].name, search_name)) {
            show_product_info(i);
            found = 1;
        }
    }
    if (!found) printf("Produkt nenalezen.\n");
}

// vyhledat produkt podle ceny

void search_product_by_price() {
    double min, max;
    printf("Minimalni prodejni cena: ");
    scanf("%lf", &min);
    printf("Maximalni prodejni cena: ");
    scanf("%lf", &max);
    int found = 0;
    for (int i = 0; i < product_count; i++) {
        if (warehouse[i].sale_price >= min && warehouse[i].sale_price <= max) {
            show_product_info(i);
            found = 1;
        }
    }
    if (!found) printf("V teto cenove relaci nic nemame.\n");
}

// smazání produktu

void delete_product() {
    show_products();
    if (product_count == 0) return;
    int id;
    printf("Zadejte ID ke smazani: ");
    scanf("%d", &id);
    if (id < 0 || id >= product_count) return;

    for (int i = id; i < product_count - 1; i++) {
        warehouse[i] = warehouse[i + 1];
        warehouse[i].index = i;
    }
    product_count--;
    warehouse = realloc(warehouse, product_count * sizeof(Product));
    save_to_file();
    printf("Smazano a preindexovano.\n");
}

// edit

void edit_product() {
    show_products();
    if (product_count == 0) return;
    int id;
    printf("Zadejte ID k uprave: ");
    scanf("%d", &id);
    if (id < 0 || id >= product_count) return;

    int choice;
    do {
        printf("\nUprava produktu %s:\n", warehouse[id].name);
        printf("1. Nazev\n2. Nakupni cena\n3. Prodejni cena\n4. Pocet kusu\n5. DPH\n6. Zpet\nVolba: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: scanf("%49s", warehouse[id].name); break;
            case 2: scanf("%lf", &warehouse[id].purchase_price); break;
            case 3: scanf("%lf", &warehouse[id].sale_price); break;
            case 4: scanf("%d", &warehouse[id].quantity); break;
            case 5: scanf("%d", &warehouse[id].vat_level); break;
        }
        if (choice >= 1 && choice <= 5) save_to_file();
    } while (choice != 6);
}

// menu

int main() {
    load_from_file();
    int choice;
    while (1) {
        printf("\n--- SKLADOVY SYSTEM ---\n");
        printf("1. Zobrazit vse\n2. Vyhledat podle jmena\n3. Vyhledat podle ceny\n4. Pridat produkt\n5. Detail podle ID\n6. Smazat produkt\n7. Upravit produkt\n8. Konec\n");
        printf("Vase volba: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: show_products(); break;
            case 2: search_product_by_name(); break;
            case 3: search_product_by_price(); break;
            case 4: add_product(); break;
            case 5: {
                int id;
                printf("ID: ");
                scanf("%d", &id);
                if (id >= 0 && id < product_count) show_product_info(id);
                break;
            }
            case 6: delete_product(); break;
            case 7: edit_product(); break;
            case 8: free(warehouse); return 0;
            default: printf("Neplatna volba.\n");
        }
    }
}