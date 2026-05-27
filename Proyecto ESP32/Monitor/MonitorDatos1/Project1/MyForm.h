	#pragma once

	namespace Project1 {

		using namespace System;
		using namespace System::IO::Ports;
		using namespace System::ComponentModel;
		using namespace System::Collections;
		using namespace System::Windows::Forms;
		using namespace System::Data;
		using namespace System::Drawing;

		public ref class MyForm : public System::Windows::Forms::Form
		{
		public:
			MyForm(void)
			{
				InitializeComponent();
				array<String^>^ puertos = SerialPort::GetPortNames();

				for each (String ^ puerto in puertos)
				{
					cbPuertos->Items->Add(puerto);
				}
			}

		protected:
			/// Limpiar los recursos que se estén usando.
			~MyForm()
			{
				if (components)
				{
					delete components;
				}
			}
		private: System::Windows::Forms::Button^ btnBotton;
		protected:

		private: System::Windows::Forms::TextBox^ txtMonitor;
		private: System::Windows::Forms::ComboBox^ cbPuertos;
		private: System::IO::Ports::SerialPort^ serialPort1;
		private: System::ComponentModel::IContainer^ components;

		protected:

		private:
	#pragma region Windows Form Designer generated code
			/// </summary>
			void InitializeComponent(void)
			{
				this->components = (gcnew System::ComponentModel::Container());
				this->btnBotton = (gcnew System::Windows::Forms::Button());
				this->txtMonitor = (gcnew System::Windows::Forms::TextBox());
				this->cbPuertos = (gcnew System::Windows::Forms::ComboBox());
				this->serialPort1 = (gcnew System::IO::Ports::SerialPort(this->components));
				this->SuspendLayout();
				// btnBotton
				this->btnBotton->BackColor = System::Drawing::Color::YellowGreen;
				this->btnBotton->Location = System::Drawing::Point(473, 40);
				this->btnBotton->Name = L"btnBotton";
				this->btnBotton->Size = System::Drawing::Size(121, 85);
				this->btnBotton->TabIndex = 0;
				this->btnBotton->Text = L"conectar";
				this->btnBotton->UseVisualStyleBackColor = false;
				this->btnBotton->Click += gcnew System::EventHandler(this, &MyForm::btnBotton_Click); 
				// txtMonitor
				this->txtMonitor->Location = System::Drawing::Point(3, 244);
				this->txtMonitor->Multiline = true;
				this->txtMonitor->Name = L"txtMonitor";
				this->txtMonitor->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
				this->txtMonitor->Size = System::Drawing::Size(1116, 349);
				this->txtMonitor->TabIndex = 1;
				// cbPuertos
				this->cbPuertos->FormattingEnabled = true;
				this->cbPuertos->Location = System::Drawing::Point(430, 131);
				this->cbPuertos->Name = L"cbPuertos";
				this->cbPuertos->Size = System::Drawing::Size(191, 28);
				this->cbPuertos->TabIndex = 2; 
				// MyForm
				this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(1116, 711);
				this->Controls->Add(this->cbPuertos);
				this->Controls->Add(this->txtMonitor);
				this->Controls->Add(this->btnBotton);
				this->Name = L"MyForm";
				this->Text = L"MyForm";
				this->ResumeLayout(false);
				this->PerformLayout();

			}
	#pragma endregion
		private: System::Void btnBotton_Click(System::Object^ sender, System::EventArgs^ e) {
			serialPort1->PortName = cbPuertos->Text;

			serialPort1->BaudRate = 115200;

			serialPort1->Open();

			txtMonitor->AppendText("Conectado al ESP32\r\n");

			serialPort1->DataReceived +=
				gcnew SerialDataReceivedEventHandler(
					this,
					&MyForm::datosRecibidos
				);
		}
	private:

		delegate void delegadoTexto(String^ texto);

		void mostrarTexto(String^ texto)
		{
			if (txtMonitor->InvokeRequired)
			{
				delegadoTexto^ d =
					gcnew delegadoTexto(this, &MyForm::mostrarTexto);

				this->Invoke(d, texto);
			}
			else
			{
				txtMonitor->AppendText(texto + "\r\n");
			}
		}

		void datosRecibidos(
			Object^ sender,
			SerialDataReceivedEventArgs^ e
		)
		{
			String^ datos = serialPort1->ReadExisting();

			mostrarTexto(datos);
		}
		};
	}
