
<h1>TV Alarm with Arduino UNO</h1>

A stealth infrared alarm built with an **Arduino UNO R3**. When someone tries to turn on the TV with the remote, the system catches the IR signal, flashes a red warning LED, and sounds a continuous dual-tone siren—it won't stop until you hit the secret disarm button.

<h3>Circuit</h3>
<img width="1280" height="720" alt="4f03580f-d54f-4fcf-83fb-daa2fce37598" src="https://github.com/user-attachments/assets/62799a3d-a5f6-41de-90c0-74347303d566" />

<h3>Ciruit Diagram</h3>
<img width="1344" height="756" alt="image" src="https://github.com/user-attachments/assets/75937262-69ad-4d80-8c98-0d8b33fe15a9" />


<h3>Simulation</h3>

https://github.com/user-attachments/assets/8d6d8674-8182-4c13-8d73-e02bdca38f28

<h3>Hardware used</h3>

| Category | Component | Quantity | Notes |
| :--- | :--- | :---: | :--- |
| **Microcontroller** | Arduino UNO R3 | 1 | Main board |
| **IR Receiver** | KY-022 (`IR receiver`) | 1 | Detects TV remote signals |
| **Buzzer** | KY-006 (`Passive buzzer`) | 1 | Generates the dual-tone siren |
| **LED** | KY-016 (`RGB LED`) | 1 | Uses Red (`R`) pin only |
| **Prototyping** | Breadboard | 1 | Connects power/ground rails |
| **Wiring** | Jumper wires | 1 set | Connects modules to UNO R3 |


<h3>Wiring</h3>
<table>
  <thead>
    <tr>
      <th align="left">Component</th>
      <th align="left">Module Pin</th>
      <th align="left">Arduino UNO R3 Pin</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td rowspan="3"><strong>KY-022 IR Receiver</strong></td>
      <td><code>S</code> (Signal)</td>
      <td>Pin 11</td>
    </tr>
    <tr>
      <td><code>VCC</code> (Middle)</td>
      <td>5V (via breadboard <code>+</code> rail)</td>
    </tr>
    <tr>
      <td><code>-</code> (GND)</td>
      <td>GND (via breadboard <code>-</code> rail)</td>
    </tr>
    <tr>
      <td rowspan="2"><strong>KY-006 Passive Buzzer</strong></td>
      <td><code>S</code> (Signal)</td>
      <td>Pin 8</td>
    </tr>
    <tr>
      <td><code>-</code> (GND)</td>
      <td>GND (via breadboard <code>-</code> rail)</td>
    </tr>
    <tr>
      <td rowspan="2"><strong>KY-016 RGB LED</strong></td>
      <td><code>R</code> (Red)</td>
      <td>Pin 9</td>
    </tr>
    <tr>
      <td><code>-</code> (GND)</td>
      <td>GND (via breadboard <code>-</code> rail)</td>
    </tr>
  </tbody>
</table>
<p><em>(Note: Middle pin on the KY-006 buzzer and the <code>G</code>/<code>B</code> pins on the KY-016 LED are left unconnected.)</em></p>
<h2>Setup</h2>
<ol>
  <li>Install the <strong><code>IRremote</code></strong> library (by <em>shirriff, z3t0, ArminJo</em>) via the Arduino IDE Library Manager.</li>
  <li>Upload the main sketch below directly to your Arduino UNO R3.</li>
  <li>Open <strong>Tools &rarr; Serial Monitor</strong> and set the baud rate to <strong>9600</strong>.</li>
  <li>Point your TV remote at the <code>KY-022</code> receiver and press the <strong>Power</strong> button and your chosen <strong>Disarm</strong> button. The sketch automatically logs each button's <code>0x...</code> hex command code (<code>Detected IR button: 0x...</code>) in the Serial Monitor.</li>
  <li>Replace the placeholder values for <code>TV_POWER_CODE</code> and <code>DISARM_CODE</code> at the top of the sketch with your logged codes, then re-upload.</li>
  <li>Place the breadboard near the TV bezel—infrared light bounces off walls and ceilings, so it can still pick up the remote signal.</li>
</ol>
