#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Book.hpp"
#include "LibraryCard.hpp"
#include <string>
using namespace library;
using namespace std;

TEST_CASE("בדיקות עבור מחלקת Book - בנאים ופעולות בסיסיות") {
    // בדיקה 1: בנאי ברירת מחדל מאתחל ערכים ריקים
    Book b1;
    CHECK(b1.getTitle() == "");
    CHECK(b1.getPrice() == 0.0);
    CHECK(b1.getAuthor().name == "");

    // בדיקה 2: בנאי עם פרמטרים מאתחל ערכים נכונים
    Author a1 = {"Author A", 1980,"Israel"};
    Book b2("Book Title", a1, 50.0);
    CHECK(b2.getTitle() == "Book Title");
    CHECK(b2.getPrice() == 50.0);
    CHECK(b2.getAuthor().name == "Author A");
    CHECK(b2.getAuthor().birthYear == 1980);

    // בדיקה 3: עדכון מחיר הספר באמצעות Setter
    b2.setPrice(59.90);
    CHECK(b2.getPrice() == 59.90);

    // בדיקה 4: בנאי העתקה משכפל את הנתונים במדויק
    Book b3 = b2;
    CHECK(b3.getTitle() == "Book Title");
    CHECK(b3.getPrice() == 59.90);
}

TEST_CASE("בדיקות עבור מונה הספרים הסטטי ומחזור חיים") {
    int currentCount = Book::getBookCount();

    // בדיקה 5: הוספת ספר חדש דינמית מעלה את המונה הסטטי
    Book* b = new Book();
    CHECK(Book::getBookCount() == currentCount + 1);

    // בדיקה 6: מחיקת ספר מהזיכרון מורידה את המונה הסטטי בחזרה
    delete b;
    CHECK(Book::getBookCount() == currentCount);
}

TEST_CASE("בדיקות שינוי נתוני סופר") {
    Author a = {"Original", 1990,"Israel"};
    Book b("Title", a, 20);
    
    // בדיקה 7: שינוי שם הסופר דרך פונקציית ההפניה הלא-קבועה
    b.getAuthor().name = "Changed";
    CHECK(b.getAuthor().name == "Changed");
}

TEST_CASE("בדיקות עבור מחלקת LibraryCard - אתחול והוספה") {
    // בדיקה 8: כרטיס ברירת מחדל מאותחל עם גודל 0 וקיבולת 10
    LibraryCard c1;
    CHECK(c1.getSize() == 0);
    CHECK(c1.getCapacity() == 10);

    // בדיקה 9: כרטיס עם קיבולת מותאמת אישית
    LibraryCard c2(5);
    CHECK(c2.getSize() == 0);
    CHECK(c2.getCapacity() == 5);

    // בדיקה 10: הוספת ספר לכרטיס מעלה את כמות הספרים ל-1
    Author a = {"Test", 2000};
    Book b("Book1", a, 10);
    c2.addBook(&b);
    CHECK(c2.getSize() == 1);
}

TEST_CASE("בדיקת הגדלה דינמית של כרטיס") {
    // בדיקה 11: הגדלה אוטומטית של המערך הדינמי פי 2 כשהכרטיס מלא
    LibraryCard card(2);
    Book b1, b2, b3;
    card.addBook(&b1);
    card.addBook(&b2);
    CHECK(card.getSize() == 2);
    CHECK(card.getCapacity() == 2);

    card.addBook(&b3); 
    CHECK(card.getSize() == 3);
    CHECK(card.getCapacity() == 4);
}

TEST_CASE("בדיקות מונה כרטיסים סטטי ומזהה ייחודי") {
    int startCount = LibraryCard::getCardCount();
    
    // בדיקה 12: יצירת כרטיס חדש מעלה את מונה הכרטיסים הסטטי
    LibraryCard c1;
    CHECK(LibraryCard::getCardCount() == startCount + 1);

    // בדיקה 13: לכל כרטיס מיוצר מספר סידורי ייחודי ועולה
    LibraryCard c2;
    CHECK(c2.getCardNumber() > c1.getCardNumber());
}

TEST_CASE("בדיקות בנאי העתקה של LibraryCard") {
    LibraryCard c1(2);
    Book b1, b2;
    c1.addBook(&b1);
    c1.addBook(&b2);

    // בדיקה 14: העתקת כרטיס עם ספרים יוצרת העתק עם אותו הגודל
    LibraryCard c2 = c1;
    CHECK(c2.getSize() == 2);
    CHECK(c2.getCapacity() == c1.getCapacity());

    // בדיקה 15: בנאי העתקה עובד בצורה תקינה גם על כרטיס ריק
    LibraryCard emptyCard1;
    LibraryCard emptyCard2 = emptyCard1;
    CHECK(emptyCard2.getSize() == 0);
}

TEST_CASE("בדיקות אופרטור השמה של LibraryCard") {
    LibraryCard c1(5);
    Book b1;
    c1.addBook(&b1);

    LibraryCard c2;
    c2 = c1;
    // בדיקה 16: אופרטור השמה מעתיק את הגודל של הכרטיס המקורי
    CHECK(c2.getSize() == 1);

    // בדיקה 17: אופרטור השמה לכרטיס שכבר מכיל ספרים מנקה את הזיכרון הישן
    LibraryCard c3(2);
    Book b2, b3;
    c3.addBook(&b2);
    c3.addBook(&b3);
    c3 = c1;
    CHECK(c3.getSize() == 1);

    // בדיקה 18: הגנה מפני העתקה עצמית משאירה את המידע שלם
    c1 = c1;
    CHECK(c1.getSize() == 1);
}

TEST_CASE("בדיקות קצה ומחזור חיים משולב") {
    int startCards = LibraryCard::getCardCount();
    {
        LibraryCard localCard;
        // בדיקה 19: מונה כרטיסים עולה זמנית בתוך בלוק קוד פנימי
        CHECK(LibraryCard::getCardCount() == startCards + 1);
    }
    // בדיקה 20: מונה כרטיסים יורד אוטומטית כשהכרטיס הזמני נהרס ביציאה מהבלוק
    CHECK(LibraryCard::getCardCount() == startCards);
}