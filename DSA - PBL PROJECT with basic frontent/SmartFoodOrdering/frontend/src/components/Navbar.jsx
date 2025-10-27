export default function Navbar() {
  return (
    <nav className="bg-blue-500 text-white p-4 flex justify-between">
      <h1 className="font-bold text-xl">Smart Food Delivery</h1>
      <div>
        <a href="/menu" className="mr-4 hover:underline">Menu</a>
        <a href="/cart" className="hover:underline">Cart</a>
      </div>
    </nav>
  );
}
