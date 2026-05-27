
// MFCmonitorDlg.cpp: archivo de implementación

#include "pch.h"
#include "framework.h"
#include "MFCmonitor.h"
#include "MFCmonitorDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// Cuadro de diálogo CAboutDlg utilizado para el comando Acerca de

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Datos del cuadro de diálogo
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // Compatibilidad con DDX/DDV

// Implementación
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

// Cuadro de diálogo de CMFCmonitorDlg

CMFCmonitorDlg::CMFCmonitorDlg(CWnd* pParent /*= nullptr*/)
	: CDialogEx(IDD_MFCMONITOR_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCmonitorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMFCmonitorDlg, CDialogEx)
	ON_BN_CLICKED(
		IDC_BUTTON1,
		&CMFCmonitorDlg::OnBnClickedBtnConectar
	)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CMFCmonitorDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON1, &CMFCmonitorDlg::OnBnClickedBtnConectar)
	ON_CBN_SELCHANGE(IDC_COMBO_COM, &CMFCmonitorDlg::OnCbnSelchangeComboCom)
END_MESSAGE_MAP()


// Controladores de mensajes de CMFCmonitorDlg
BOOL CMFCmonitorDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Agregar el elemento de menú "Acerca de..." al menú del sistema.

	// IDM_ABOUTBOX debe estar en el intervalo de comandos del sistema.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Establecer el icono para este cuadro de diálogo.  El marco de trabajo realiza esta operación
	//  automáticamente cuando la ventana principal de la aplicación no es un cuadro de diálogo
	SetIcon(m_hIcon, TRUE);			// Establecer icono grande
	SetIcon(m_hIcon, FALSE);		// Establecer icono pequeño

	// TODO: agregar aquí inicialización adicional
	CComboBox* combo =
		(CComboBox*)GetDlgItem(IDC_COMBO_COM);

	combo->AddString(L"COM3");
	combo->AddString(L"COM4");
	combo->AddString(L"COM5");
	combo->AddString(L"COM6");

	return TRUE;  // Devuelve TRUE  a menos que establezca el foco en un control
}

void CMFCmonitorDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// Si agrega un botón Minimizar al cuadro de diálogo, necesitará el siguiente código
//  para dibujar el icono.  Para aplicaciones MFC que utilicen el modelo de documentos y vistas,
//  esta operación la realiza automáticamente el marco de trabajo.

void CMFCmonitorDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // Contexto de dispositivo para dibujo

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Centrar icono en el rectángulo de cliente
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Dibujar el icono
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// El sistema llama a esta función para obtener el cursor que se muestra mientras el usuario arrastra
//  la ventana minimizada.
HCURSOR CMFCmonitorDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CMFCmonitorDlg::OnBnClickedButton1()
{
	// TODO: Agregue aquí su código de controlador de notificación de control
}

void CMFCmonitorDlg::OnBnClickedBtnConectar()
{
	// TODO: Agregue aquí su código de controlador de notificación de control
	CString puerto;

	GetDlgItemText(
		IDC_COMBO_COM,
		puerto
	);

	hSerial = CreateFile(
		puerto,
		GENERIC_READ | GENERIC_WRITE,
		0,
		0,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		0
	);

	if (hSerial == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox(L"No se pudo conectar");
		return;
	}

	DCB dcbSerialParams = { 0 };

	dcbSerialParams.DCBlength =
		sizeof(dcbSerialParams);

	GetCommState(
		hSerial,
		&dcbSerialParams
	);

	dcbSerialParams.BaudRate =
		CBR_115200;

	dcbSerialParams.ByteSize = 8;

	dcbSerialParams.StopBits =
		ONESTOPBIT;

	dcbSerialParams.Parity =
		NOPARITY;

	SetCommState(
		hSerial,
		&dcbSerialParams
	);

	AfxMessageBox(L"ESP32 conectado");
	LeerDatos();
}

void CMFCmonitorDlg::OnCbnSelchangeComboCom()
{
	// TODO: Agregue aquí su código de controlador de notificación de control
}
void CMFCmonitorDlg::LeerDatos()
{
	char c;

	DWORD bytesRead;

	CString linea = L"";

	while (true)
	{
		ReadFile(
			hSerial,
			&c,
			1,
			&bytesRead,
			NULL
		);

		if (bytesRead > 0)
		{
			if (c == '\n')
			{
				int p1 = linea.Find(L",");

				int p2 = linea.ReverseFind(',');

				if (p1 != -1 && p2 != -1 && p1 != p2)
				{
					CString temp =
						linea.Left(p1);

					CString nivel =
						linea.Mid(
							p1 + 1,
							p2 - p1 - 1
						);

					CString presion =
						linea.Mid(p2 + 1);

					SetDlgItemText(
						IDC_TEMP,
						temp + L" C"
					);

					SetDlgItemText(
						IDC_NIVEL,
						nivel + L" cm"
					);

					SetDlgItemText(
						IDC_PRESION,
						presion + L" hPa"
					);

					// ===== ALARMAS =====
					CString alarma;
					alarma = L"";

					float t = _wtof(temp);

					float n = _wtof(nivel);

					float p = _wtof(presion);

					if (t > 26)
					{
						alarma += L"Temperatura alta\n";
					}

					if (n < 10)
					{
						alarma += L"Nivel bajo\n";
					}

					if (p > 1015)
					{
						alarma += L"Presion alta\n";
					}

					if (alarma == L"")
					{
						alarma = L"Sin alarmas";
					}

					SetDlgItemText(
						IDC_ALARMA,
						alarma
					);
				}

				linea = L"";
			}
			else if (c != '\r')
			{
				linea += c;
			}
		}
	}
}