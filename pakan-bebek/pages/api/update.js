// pages/api/esp32.js
import dbConnect from '../../lib/db'; // Sesuaikan lokasi file db connection lu
import Alat from '../../models/alat'; // Sesuaikan lokasi model Alat lu

export default async function handler(req, res) {
  await dbConnect();

  if (req.method === 'GET') {
    const { id, storage, ember } = req.query;

    if (!id) return res.status(400).json({ success: false, message: 'ID missing' });

    try {
      // Cari alat di database
      let alat = await Alat.findOne({ id_alat: id });
      
      // Update data berat (Kalau ESP32 ngirim data)
      if (storage) alat.berat_storage = parseFloat(storage);
      if (ember) alat.berat_ember = parseFloat(ember);
      
      // --- LOGIKA PINTAR (AUTO STOP) ---
      // Ini fitur baru yang kita tambahin tanpa ganggu kodingan lama
      if (alat.motor === 1 && alat.target_manual > 0) {
        if (alat.berat_ember >= (alat.target_manual - 0.1)) {
          alat.motor = 0; // Matikan motor
          alat.target_manual = 0; // Reset target
          console.log('Target tercapai, mematikan motor otomatis.');
        }
      }

      await alat.save();

      // Balas ke ESP32 dengan format JSON yang diminta
      res.status(200).json({
        motor: alat.motor,
        target: alat.target_manual
      });

    } catch (error) {
      res.status(400).json({ success: false, error: error.message });
    }
  } else {
    res.status(405).json({ message: 'Method not allowed' });
  }
}