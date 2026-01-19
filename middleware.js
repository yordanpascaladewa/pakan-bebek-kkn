// middleware.js
import { NextResponse } from 'next/server';

export function middleware(request) {
  const { pathname } = request.nextUrl;
  
  // Cek apakah user punya kue 'token_masuk'
  const isAuth = request.cookies.get('token_masuk');

  // Daftar halaman yang BISA diakses tanpa login (Login page, API, Gambar)
  if (
    pathname.startsWith('/_next') || // File system Next.js
    pathname.startsWith('/api') ||   // Biar API tetep jalan
    pathname === '/login' ||         // Halaman login itu sendiri
    pathname === '/favicon.ico'
  ) {
    return NextResponse.next();
  }

  // Kalau GAK punya tiket, paksa pindah ke /login
  if (!isAuth) {
    return NextResponse.redirect(new URL('/login', request.url));
  }

  return NextResponse.next();
}