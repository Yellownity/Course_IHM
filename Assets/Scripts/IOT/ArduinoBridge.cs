using UnityEngine;
using System;
using System.IO.Ports;


public class ArduinoBridge : MonoBehaviour
{
    public string portName = "COM3";
    public int baudRate = 9600;
    private SerialPort port;

    void Start()
    {
        port = new SerialPort(portName, baudRate);
        port.ReadTimeout = 50;
        port.Open();
        Debug.Log($"Serial opened on {portName}");
    }

    void Update()
    {
        if (port == null || !port.IsOpen) return;

        try
        {
            string line = port.ReadLine().Trim();
            // Traite ta donnée ici (ex. int.Parse(line))
        }
        catch (TimeoutException) { }
    }

    public void Envoyer(string message)
    {
        if (port != null && port.IsOpen)
            port.WriteLine(message);
    }

    void OnApplicationQuit()
    {
        if (port != null && port.IsOpen)
            port.Close();
    }
}
