# Panduan Penggunaan Click Detection

## Cara Cepat Mulai Menggunakan

### 1. Jalankan Program

```bash
cd C:\Pranala\Graph\CreateGraphQSGGeometryNode\build\Desktop_Qt_6_9_1_MinGW_64_bit-Debug
& "appCreateGraphQSGGeometryNode.exe"
```

### 2. Input Data Node

Masukkan koordinat dalam format x,y di area input kiri:

```
0,0
10,10
20,5
15,20
5,15
```

### 3. Generate Graph

- Klik tombol "Draw Graph"
- Graph akan muncul dengan nodes (lingkaran orange) dan edges (garis biru)

### 4. Testing Click Detection

#### Klik pada Node:

- Klik pada lingkaran orange mana saja
- Popup hitam akan muncul menampilkan:
  - Nomor node (Node 1, Node 2, dst.)
  - Koordinat X dan Y

#### Klik pada Edge:

- Klik pada garis biru yang menghubungkan antar node
- Popup ungu akan muncul menampilkan:
  - Nomor edge (Edge 1, Edge 2, dst.)
  - Koordinat start point dan end point

#### Navigation:

- **Zoom**: Scroll mouse wheel untuk zoom in/out
- **Pan**: Drag dengan mouse di area kosong untuk pan
- **Reset**: Klik tombol "Reset" untuk kembali ke view awal

### 5. Generate Random Data

- Klik tombol "Generate Nodes"
- Masukkan jumlah node yang diinginkan (default: 5000)
- Klik OK
- Program akan generate random coordinates dan langsung draw graph

## Tips Penggunaan

### 1. Performance

- Untuk dataset besar (>1000 nodes), gunakan zoom untuk focus ke area tertentu
- Click detection tetap akurat di semua zoom level

### 2. Accuracy

- Node detection: akurat sampai radius 6 pixels dari center
- Edge detection: toleransi 5 pixels dari garis
- Priority: node click lebih tinggi dari edge click

### 3. Visual Feedback

- Node popup: warna hitam dengan info node
- Edge popup: warna ungu dengan info edge
- Auto-hide: popup hilang otomatis setelah 3 detik
- Manual close: klik tombol × untuk tutup popup

### 4. Data Format

- Format input: `x,y` per baris
- Contoh valid:
  ```
  0,0
  10.5,20.3
  -5,15
  100,-50
  ```

### 5. Automatic Edge Generation

Program otomatis generate edges:

- Menghubungkan node berurutan (0→1→2→3...)
- Menambah beberapa koneksi tambahan untuk demo
- Total edges ditampilkan di status

## Troubleshooting

### Program tidak merespon klik

- Pastikan mengklik tepat pada node (lingkaran) atau edge (garis)
- Coba zoom in untuk area yang lebih besar
- Cek apakah ada popup yang masih aktif

### Popup tidak muncul

- Pastikan mengklik pada area yang benar
- Cek console untuk error messages
- Restart program jika perlu

### Performance lambat

- Kurangi jumlah nodes untuk testing
- Tutup popup yang tidak perlu
- Gunakan zoom untuk focus ke area kecil

## Contoh Test Cases

### Test Case 1: Basic Functionality

```
Input:
0,0
10,0
10,10
0,10

Expected:
- 4 nodes in square formation
- 5 edges (4 consecutive + 1 diagonal)
- All nodes clickable
- All edges clickable
```

### Test Case 2: Large Dataset

```
Generate 1000 random nodes
Expected:
- Smooth rendering
- Accurate click detection
- Responsive zoom/pan
```

### Test Case 3: Edge Cases

```
Input:
0,0
0,0
1,1

Expected:
- Handle overlapping nodes
- Distinct click detection
- Proper popup positioning
```

Program sudah siap untuk digunakan dengan full click detection functionality!
