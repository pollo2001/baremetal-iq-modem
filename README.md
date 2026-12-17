# baremetal-iq-modem
Bare-metal C implementation of a full-duplex modem pipeline, from TX bitstream modulation to RX sampling and recovery.

```mermaid
flowchart LR
    subgraph TX_DIG ["TX Digital Baseband (C / HLS)"]
        direction LR
        BITS_IN(["Raw Bits"]) --> MOD["Modulator<br/>(BPSK/QPSK I/Q)"]
        MOD --> TX_FIR["Pulse-Shaping<br/>RRC Filter"]
    end

    subgraph TX_RF ["TX Analog / RF Front-End"]
        direction LR
        DAC["Dual DAC<br/>(I & Q)"] --> UP["Upconverter<br/>(I/Q Mixer)"]
        UP --> PA["Power<br/>Amplifier (PA)"]
    end

    subgraph CH ["Air / Channel"]
        ANT_TX(("TX Ant")) -.->|"AWGN + Phase Offset"| ANT_RX(("RX Ant"))
    end

    subgraph RX_RF ["RX Analog / RF Front-End"]
        direction LR
        LNA["Low-Noise<br/>Amplifier (LNA)"] --> DOWN["Downconverter<br/>(I/Q Mixer)"]
        DOWN --> ADC["Dual ADC<br/>(I & Q)"]
    end

    subgraph RX_DIG ["RX Digital Baseband (C / HLS)"]
        direction LR
        RX_FIR["Matched<br/>RRC Filter"] --> DEMOD["Demodulator<br/>(I/Q Slicer)"]
        DEMOD --> BITS_OUT(["Recovered Bits<br/>+ BER"])
    end

    TX_FIR --> DAC
    PA --> ANT_TX
    ANT_RX --> LNA
    ADC --> RX_FIR

    LO(["LO / PLL"]) --> UP
    LO --> DOWN
```
