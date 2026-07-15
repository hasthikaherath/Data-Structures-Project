import React, { useState, useEffect } from 'react';
import { PackageSearch, Plus, Undo2, ShoppingCart, RefreshCw, Trash2, Edit } from 'lucide-react';
import * as api from './api';

function App() {
  const [inventory, setInventory] = useState([]);
  const [restockQueue, setRestockQueue] = useState([]);
  const [loading, setLoading] = useState(true);
  
  // Modal state
  const [showAddModal, setShowAddModal] = useState(false);
  const [newItem, setNewItem] = useState({ name: '', qty: '', price: '', category: '' });

  const fetchData = async () => {
    try {
      setLoading(true);
      const data = await api.getInventory();
      // data might come back as array or inside an object if not valid JSON array but engine returned correctly
      setInventory(Array.isArray(data) ? data : []);
      
      const restockData = await api.getRestockQueue();
      setRestockQueue(Array.isArray(restockData) ? restockData : []);
    } catch (err) {
      console.error(err);
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    fetchData();
  }, []);

  const handleAddSubmit = async (e) => {
    e.preventDefault();
    if (!newItem.name || !newItem.qty || !newItem.price || !newItem.category) return;
    
    await api.addItem(newItem);
    setShowAddModal(false);
    setNewItem({ name: '', qty: '', price: '', category: '' });
    fetchData();
  };

  const handleDelete = async (id) => {
    if (window.confirm('Are you sure you want to delete this item?')) {
      await api.deleteItem(id);
      fetchData();
    }
  };

  const handleUpdateQty = async (id, currentQty) => {
    const newQty = prompt('Enter new quantity:', currentQty);
    if (newQty !== null && newQty !== '') {
      await api.updateQty(id, parseInt(newQty, 10));
      fetchData();
    }
  };

  const handleUpdatePrice = async (id, currentPrice) => {
    const newPrice = prompt('Enter new price:', currentPrice);
    if (newPrice !== null && newPrice !== '') {
      await api.updatePrice(id, parseFloat(newPrice));
      fetchData();
    }
  };

  const handleUndo = async () => {
    await api.undoAction();
    fetchData();
  };

  const handleProcessRestock = async () => {
    await api.processRestock();
    fetchData();
  };

  const totalValue = inventory.reduce((sum, item) => sum + (item.qty * item.price), 0);
  const lowStockCount = inventory.filter(item => item.qty <= 5).length;

  return (
    <div className="app-container">
      <header>
        <div className="flex-center gap-2">
          <PackageSearch size={40} color="#60a5fa" />
          <h1>Nexus Inventory</h1>
        </div>
        <div className="flex-center gap-2">
          <button className="btn btn-primary" onClick={handleUndo}>
            <Undo2 size={18} /> Undo Last Action
          </button>
          <button className="btn btn-primary" onClick={() => setShowAddModal(true)}>
            <Plus size={18} /> Add Item
          </button>
        </div>
      </header>

      <div className="stats-grid">
        <div className="glass-panel stat-card">
          <div className="stat-icon"><ShoppingCart size={24} /></div>
          <div className="stat-info">
            <h3>Total Items</h3>
            <p>{inventory.length}</p>
          </div>
        </div>
        <div className="glass-panel stat-card">
          <div className="stat-icon" style={{color: '#f59e0b', background: 'rgba(245, 158, 11, 0.2)'}}>
            <RefreshCw size={24} />
          </div>
          <div className="stat-info">
            <h3>Low Stock</h3>
            <p>{lowStockCount}</p>
          </div>
        </div>
        <div className="glass-panel stat-card">
          <div className="stat-icon" style={{color: '#10b981', background: 'rgba(16, 185, 129, 0.2)'}}>
            <PackageSearch size={24} />
          </div>
          <div className="stat-info">
            <h3>Total Value</h3>
            <p>${totalValue.toFixed(2)}</p>
          </div>
        </div>
      </div>

      <div className="glass-panel table-container">
        {loading ? (
          <div style={{padding: '3rem', textAlign: 'center'}}>Loading inventory...</div>
        ) : (
          <table>
            <thead>
              <tr>
                <th>ID</th>
                <th>Name</th>
                <th>Category</th>
                <th>Price</th>
                <th>Quantity</th>
                <th className="text-right">Actions</th>
              </tr>
            </thead>
            <tbody>
              {inventory.length === 0 ? (
                <tr>
                  <td colSpan="6" style={{textAlign: 'center', padding: '2rem'}}>No items found. Add some!</td>
                </tr>
              ) : (
                inventory.map(item => (
                  <tr key={item.id}>
                    <td>#{item.id}</td>
                    <td style={{fontWeight: '600'}}>{item.name}</td>
                    <td><span className="badge" style={{background: 'rgba(255,255,255,0.1)'}}>{item.category}</span></td>
                    <td>${item.price.toFixed(2)}</td>
                    <td>
                      {item.qty <= 5 ? (
                        <span className="badge badge-warning">{item.qty} (Low)</span>
                      ) : (
                        <span>{item.qty}</span>
                      )}
                    </td>
                    <td className="text-right">
                      <button className="btn-icon" onClick={() => handleUpdateQty(item.id, item.qty)} title="Edit Quantity">
                        <Edit size={16} />
                      </button>
                      <button className="btn-icon" onClick={() => handleUpdatePrice(item.id, item.price)} title="Edit Price" style={{marginLeft: '0.5rem'}}>
                        <span style={{fontSize: '14px', fontWeight: 'bold'}}>$</span>
                      </button>
                      <button className="btn-icon delete" onClick={() => handleDelete(item.id)} title="Delete Item" style={{marginLeft: '0.5rem'}}>
                        <Trash2 size={16} />
                      </button>
                    </td>
                  </tr>
                ))
              )}
            </tbody>
          </table>
        )}
      </div>

      {restockQueue.length > 0 && (
        <div className="glass-panel table-container mt-4">
          <div style={{padding: '1.5rem', display: 'flex', justifyContent: 'space-between', alignItems: 'center'}}>
            <h2 style={{fontSize: '1.5rem'}}>Pending Restocks ({restockQueue.length})</h2>
            <button className="btn btn-primary" onClick={handleProcessRestock}>
              Process Next Restock
            </button>
          </div>
        </div>
      )}

      {showAddModal && (
        <div className="modal-overlay">
          <div className="glass-panel modal-content">
            <div className="modal-header">
              <h2>Add New Item</h2>
              <button className="btn-icon delete" onClick={() => setShowAddModal(false)}>✕</button>
            </div>
            <form onSubmit={handleAddSubmit}>
              <div className="form-group">
                <label>Item Name</label>
                <input 
                  type="text" 
                  value={newItem.name} 
                  onChange={e => setNewItem({...newItem, name: e.target.value})} 
                  required 
                />
              </div>
              <div style={{display: 'grid', gridTemplateColumns: '1fr 1fr', gap: '1rem'}}>
                <div className="form-group">
                  <label>Quantity</label>
                  <input 
                    type="number" 
                    min="0"
                    value={newItem.qty} 
                    onChange={e => setNewItem({...newItem, qty: e.target.value})} 
                    required 
                  />
                </div>
                <div className="form-group">
                  <label>Price ($)</label>
                  <input 
                    type="number" 
                    min="0"
                    step="0.01"
                    value={newItem.price} 
                    onChange={e => setNewItem({...newItem, price: e.target.value})} 
                    required 
                  />
                </div>
              </div>
              <div className="form-group">
                <label>Category</label>
                <input 
                  type="text" 
                  value={newItem.category} 
                  onChange={e => setNewItem({...newItem, category: e.target.value})} 
                  required 
                />
              </div>
              <div className="form-actions">
                <button type="button" className="btn" onClick={() => setShowAddModal(false)}>Cancel</button>
                <button type="submit" className="btn btn-primary">Add Item</button>
              </div>
            </form>
          </div>
        </div>
      )}
    </div>
  );
}

export default App;
