export default function FoodCard({ food, onAdd }) {
  return (
    <div className="bg-white shadow-lg rounded-lg p-4 m-2 flex justify-between items-center">
      <div>
        <h3 className="text-xl font-bold">{food.name}</h3>
        <p className="text-gray-500">{food.price} ₹</p>
      </div>
      <button
        onClick={() => onAdd(food)}
        className="bg-blue-500 text-white px-3 py-1 rounded hover:bg-blue-600"
      >
        Add
      </button>
    </div>
  );
}
