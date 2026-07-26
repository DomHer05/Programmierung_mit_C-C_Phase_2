//Baudrate definieren
#define BAUDRATE 9600
//Globale Variablen definieren
double nOperand1 = 0.0;
double nOperand2 = 0.0;
char cOperation = ' ';
bool bError = false;
String sErrorText;
//Funktionsprototypen deklarieren
void parseString(String sCalculation);
double calculateResult();

void setup() 
{
  //Serielle Kommunikation mit Baudrate von 9600 beginnen
  Serial.begin(BAUDRATE);
}

void loop() 
{
  //Prüfen, ob Daten auf der seriellen Schnittstelle vorhanden sind
  if (Serial.available() > 0)
  {
      //Return String definieren
      String sReturnString = ""; 
      //String von der seriellen Schnittstelle bis zu einem \n einlesen
      //\n steht für einen Zeilenumbruch
      String sSerialInput = Serial.readStringUntil('\n');
      //Prüfen ob der gelesene String Zeichen enthält
      if(sSerialInput.length() > 0)
      {
        //Fehlervariablen zurücksetzten
        bError = false;
        sErrorText = "";
        //Funktionsaufruf für das parsen des Input Strings
        parseString(sSerialInput);
        //Prüfen, ob es einen Fehler beim Parsen gab
        if (!bError)
        {
          //Kein Fehler beim Parsen --> Funktionsaufruf für die Berechnung des Ergebnisses
          double nResult = calculateResult();
          //Prüfen, ob es einen Fehler beim Berechnen gab
          if (!bError)
          {
            //Kein Fehler beim Berechnen --> Ergebnis der Berechnung in den Return String speichern
            sReturnString = String(nResult);
          }
          else
          {
            //Fehler beim Berechnen --> Fehler Text in Return String speichern
            sReturnString = sErrorText;
          }
        }
        else
        {
          //Fehler beim Parsen --> Fehler Text in Return String speichern
          sReturnString = sErrorText;
        }
      }
      else
      {
        //Fehler: Gelesener String enhält keine Zeichen
        sReturnString = "Meldung: Fehlerhafter String!";
      } 
      //Return String auf über die serielle Schnittstelle ausgeben
      Serial.println(sReturnString);  
  }
}


//Funktion für das Parsen des String
void parseString(String sCalculation)
{
  sCalculation.trim(); // Führende und abschließende Leerzeichen entfernen
  //Anlegen einer Variable, welche die Stelle des Operators angibt: Default Wert = -1 --> für die Fehlererkennung
  int opIndex = -1;
  
  // Operator im String suchen
  // Start beim Index 1 damit bei einer Berechnung "-10*2" nicht das erste Minus bereits als Operator erkannt wird
  for (int i = 1; i < sCalculation.length(); i++)
  {
    //Iterieren über den String bis ein Rechenoperator gefunden wurde
    char c = sCalculation.charAt(i);
    if (c == '+' || c == '-' || c == '*' || c == '/')
    {
      opIndex = i;
      //Operator in die globale Variable speichern
      cOperation = c;
      break;
    }
  }

  //String anhand der Operator-Position aufteilen
  //Prüfen, ob ein Operator gefunden wurde
  if (opIndex != -1)
  {
    //Operand 1 = "alles vor dem Rechenzeichen"
    String sOp1 = sCalculation.substring(0, opIndex);
    //Operand 2 = "alles nach dem Rechenzeichen"
    String sOp2 = sCalculation.substring(opIndex + 1);
    
    //Leerzeichen um die Zahlen entfernen
    sOp1.trim();
    sOp2.trim();
    
    //Prüfen, ob Zeichen in den Operanden Strings vorhanden sind
    if (sOp1.length() > 0 && sOp2.length() > 0)
    {
      //die Operanden-Strings auf die globalen Operanden Variablen umkopieren
      nOperand1 = sOp1.toDouble();
      nOperand2 = sOp2.toDouble();
    }
    else
    {
      //Keine Zeichen in den Operanden --> Fehler 
      bError = true;
      sErrorText = "Meldung: Fehlerhafter Operand!";
    }
  }
  else
  {
    //Kein gültiger Operator gefunden --> Fehler
    bError = true;
    sErrorText = "Meldung: Fehlerhafter Operator!";
  }
}

//Funktion zum Berechnen des Ergebnis der Berechnung
double calculateResult()
{
  //Anlegen der Ergebnis-Variable
  double nResult = 0.0;
  //Switch-case Statement, für die Berechnung des Ergebnisses
  switch (cOperation) 
  {
    //Addition
    case '+':
      nResult = nOperand1 + nOperand2;
      break;
    //Subtraktion
    case '-':
      nResult = nOperand1 - nOperand2;
      break;
    //Multiplikation
    case '*':
      nResult = nOperand1 * nOperand2;
      break;
    //Division
    case '/':
      //Prüfen, ob Division durch 0
      if (nOperand2 != 0.0)
      {
        //Keine Division durch 0 --> Berechnung durchführen
        nResult = nOperand1 / nOperand2;
      }
      else
      {
        //Division durch 0 --> Fehler
        bError = true;
        sErrorText = "Meldung: Division durch null!";
      }
      break;
    //Default-case --> Kein gültiger Operator --> Fehler
    default:
        bError = true;
        sErrorText = "Meldung: Fehlerhafter Operator!";
        break;
  }
  //Ergebnis zurückgeben
  return nResult;
}