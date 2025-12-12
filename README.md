# ESP32 Load Cell + NTC Temperature Monitoring System (OLED + LEDs)
This project monitors **weight** using an HX711 load cell amplifier and **temperature** using a 10k NTC thermistor. An SSD1306 SPI OLED display shows live readings, while a bi-color LED indicates temperature status.

## 📌 Features
- ESP32 + HX711 load cell reading  
- NTC thermistor temperature measurement  
- SPI SSD1306 OLED display output  
- Red/Green LED temperature alert  
- Serial monitoring logs  
- Custom calibration options  

## 🛠 Hardware Required
- ESP32-WROOM Dev Board  
- HX711 Load Cell Amplifier  
- Load Cell  
- SSD1306 OLED (SPI)  
- 10k NTC Thermistor  
- 10k Fixed Resistor  
- Bi-color LED (Common Cathode)  
- Jumper wires  

## 🔌 Wiring

### OLED (SSD1306 SPI)
| OLED Pin | ESP32 Pin |
|----------|-----------|
| MOSI     | 23        |
| SCK      | 18        |
| CS       | 5         |
| DC       | 4         |
| RESET    | 15        |

### HX711
| HX711 Pin | ESP32 Pin |
|-----------|-----------|
| DT        | 32        |
| SCK       | 33        |

### NTC Thermistor Voltage Divider
3.3V ---[10k Fixed]--- A0(34) ---[NTC]--- GND


### Bi-Color LED (Common Cathode)
| LED Color | ESP32 Pin |
|-----------|-----------|
| Red       | 26        |
| Green     | 27        |

## 📚 Required Arduino Libraries
Install using Library Manager:
Adafruit GFX Library
Adafruit SSD1306
HX711


## 📄 Code
Paste the full Arduino sketch from this repository:


## ⚙ How It Works
### Load Cell
- HX711 reads analog load cell data  
- `calibration_factor` adjusts weight scaling  
- 10-sample averaging for stable readings  

### Temperature Reading
- ADC reading from NTC thermistor  
- Beta equation for conversion  
- Offset added for calibration  

### OLED Display
Shows weight and system messages.

### LED Indicators
- **Red ON** → Over-temperature  
- **Green ON** → Safe temperature  

## 🔧 Calibration
### Weight Calibration
Modify the calibration factor:
```cpp
float calibration_factor = 4.23f;


Adjust until the reading matches a known weight.

Temperature Offset
const float TEMP_OFFSET_C = 60.0f;

🔥 Temperature Threshold
float tempThresholdC = 120.0f;

🖨 Sample Serial Output
Weight: 128.4 g | Motor Temp: 91.2 C
Weight: 130.1 g | Motor Temp: 92.5 C

📁 Project Structure
/ESP32_LoadCell_TempMonitor
 ├── README.md
 └── main.ino

📝 License

MIT License. Free to use and modify.

📬 Author

Project by Abhishek Soni

---

If you want, I can generate a **GitHub banner, wiring diagram image, or license file** too.